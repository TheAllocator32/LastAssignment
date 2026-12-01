/*
 * File: MainCharacter.cpp
 *
 * Contains the SacredAlgorithm(tm) to control the spider leg movement
 *
 * This file is part of Last Assignment - An athmospheric, physics-driven adventure about a forgotten autonomous physics project
 *
 * Copyright (c) 2026 Lucas G. (aka TheAllocator32)
 *
 * Licensed under the GNU General Public License, version 3
 * See the LICENSE file in the project root for details.
 */

#include "MainCharacter.hpp"
#include <3d/Scene.hpp>
#include <3d/ModelSceneNode.hpp>
#include <3d/SceneManager.hpp>
#include <whaleml/WhaleMLFile.hpp>
#include <filesystem>
#include "physics/PhysicsEngine.hpp"

static bool checkIDEmpty(Identifier id) {
    if (id != -1) {
        Logger::log(LET_CRITICAL_ERROR, "Last Assignment", "Player file malformed! Found duplicate entries! Gameplay will be impossible.");
        return false;
    }
    return true;
}

void MainCharacter::create() {
    Scene& playerFile = Scene::create();
    if (m_path.empty()) {
        Logger::log(LET_CRITICAL_ERROR, "Last Assignment", "No player path defined, gameplay will be impossible!");
        return;
    }

    playerFile.loadFile(m_path);
    if (!playerFile.isFileLoaded()) {
        Logger::log(LET_CRITICAL_ERROR, "Last Assignment", "Failed to load the player file, gameplay will be impossible!");
        return;
    }
    m_sceneID = playerFile.getID();

    if (playerFile.getSceneNodes().size() < 19) {
        Logger::log(LET_CRITICAL_ERROR, "Last Assignment", "Loaded player file did not contain the desired SceneNodes! Character incomplete, aborting. Gameplay will be impossible!");
        return;
    }
    for (auto& n : playerFile.getSceneNodes()) {
        auto& node = SceneManager::getSceneNode(n).as<ModelSceneNode>();
        auto name = node.getName();

        if (name.starts_with("Leg")) {
            // Leg
            int index=0, segment=0;
            char side = 0;
            side = name.at(3);
            index = name.at(4) - '0';
            segment = name.at(6) - '0';
            if (side == 'L') {
                if (!checkIDEmpty(m_leftLegs[index][segment]))
                    return;
                m_leftLegs[index][segment] = node.getID();
            } else if (side == 'R') {
                if (!checkIDEmpty(m_rightLegs[index][segment]))
                    return;
                m_rightLegs[index][segment] = node.getID();
            }

        } else if (name.starts_with("Eye")) { // Eye
            if (name.ends_with("L")) {
                if (!checkIDEmpty(m_eyes[0]))
                    return;
                m_eyes[0] = node.getID();
            } else if (name.ends_with("R")) {
                if (!checkIDEmpty(m_eyes[1]))
                    return;
                m_eyes[1] = node.getID();
            }

        } else if (name.starts_with("MainBody")) { // Main body
            if (!checkIDEmpty(m_mainBody))
                return;
            m_mainBody = node.getID();

        } else { // Cosmetics
            m_cosmetics.push_back(node.getID());
        }
    }

    // Joints
    std::filesystem::path jointFilePath(m_path);
    jointFilePath.replace_filename("joints.whaleml"); // Use joints.whaleml in the main character directory
    WhaleMLFile jointFile(jointFilePath.string());
    jointFile.navigate("joints");

    if (!jointFile.isValid()) {
        Logger::log(LET_CRITICAL_ERROR, "Last Assignment", "Failed to load the player joint file, required for physics. Gameplay will be impossible!");
        return;
    }
    for (int index = 0; index <= 3; index++) {
        for (int segment = 0; segment <= 1; segment++) {
            std::string limbNameL = "LegL" + std::to_string(index) + "S" + std::to_string(segment);
            std::string limbNameR = "LegR" + std::to_string(index) + "S" + std::to_string(segment);
            Identifier limbL = m_leftLegs[index][segment];
            Identifier limbR = m_rightLegs[index][segment];
            Identifier mainBody = m_mainBody;
            if (segment == 0) {
                vector3df offsetOfMainBodyL = jointFile.vector3d("MainBody." + limbNameL);
                vector3df offsetOfMainBodyR = jointFile.vector3d("MainBody." + limbNameR);
                vector3df offsetOfLimbL = jointFile.vector3d(limbNameL + ".MainBody");
                vector3df offsetOfLimbR = jointFile.vector3d(limbNameR + ".MainBody");

                m_joints["MainBody." + limbNameL] = PhysicsEngine::addJoint(JT_UNIVERSAL, mainBody, offsetOfMainBodyL, limbL, offsetOfLimbL, vector3df(0, 1, 0));
                m_joints["MainBody." + limbNameR] = PhysicsEngine::addJoint(JT_UNIVERSAL, mainBody, offsetOfMainBodyR, limbR, offsetOfLimbR, vector3df(0, 1, 0));
            } else if (segment == 1) {
                Identifier parentLimbL = m_leftLegs[index][0];
                Identifier parentLimbR = m_rightLegs[index][0];
                std::string parentLimbNameL = "LegL" + std::to_string(index) + "S" + std::to_string(0);
                std::string parentLimbNameR = "LegR" + std::to_string(index) + "S" + std::to_string(0);
                vector3df offsetOfParentLimbL = jointFile.vector3d(parentLimbNameL + "." + limbNameL);
                vector3df offsetOfParentLimbR = jointFile.vector3d(parentLimbNameR + "." + limbNameR);
                vector3df offsetOfLimbL = jointFile.vector3d(limbNameL + "." + parentLimbNameL);
                vector3df offsetOfLimbR = jointFile.vector3d(limbNameR + "." + parentLimbNameR);

                m_joints[parentLimbNameL + "." + limbNameL] = PhysicsEngine::addJoint(JT_HINGE, parentLimbL, offsetOfParentLimbL, limbL, offsetOfLimbL, vector3df(0, 0, 1));
                m_joints[parentLimbNameR + "." + limbNameR] = PhysicsEngine::addJoint(JT_HINGE, parentLimbR, offsetOfParentLimbR, limbR, offsetOfLimbR, vector3df(0, 0, -1));
            }
        }
    }

    // Standing test: the imported pose is zero for each joint. Limited motor
    // torque lets the legs yield under load while trying to hold that pose.
    constexpr float hipHoldingTorque = 0.4f;
    constexpr float kneeHoldingTorque = 0.2f;
    for (const auto& [name, joint] : m_joints) {
        if (name.starts_with("MainBody.")) {
            PhysicsEngine::setJointLimits(joint, -25.0f, 25.0f);
            PhysicsEngine::setJointTarget(joint, vector3df(0.0f), hipHoldingTorque);
        } else {
            PhysicsEngine::setJointLimits(joint, -35.0f, 35.0f);
            PhysicsEngine::setJointTarget(joint, 0.0f, kneeHoldingTorque);
        }
    }
}

void MainCharacter::simulate() {

}

void MainCharacter::destroy() {

}

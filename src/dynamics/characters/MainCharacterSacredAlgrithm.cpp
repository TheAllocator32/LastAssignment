/*
 * File: MainCharacter.cpp
 *
 * Implements the OCTaNe algorithm and more to simulate the main character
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
            m_cosmetics.push_back({node.getID(), vector3df(0.0f), quaternion(1.0f, 0.0f, 0.0f, 0.0f)});
        }
    }

    if (SceneManager::sceneNodeExists(m_mainBody)) {
        const auto& body = SceneManager::getSceneNode(m_mainBody);
        const auto inverseRotation = glm::conjugate(glm::normalize(body.getRotation()));
        for (std::size_t i = 0; i < m_eyes.size(); ++i) {
            if (!SceneManager::sceneNodeExists(m_eyes[i])) continue;
            const auto& eye = SceneManager::getSceneNode(m_eyes[i]);
            m_eyesOffsetPosition[i] = inverseRotation * (eye.getPosition() - body.getPosition());
            m_eyesOffsetRotation[i] = glm::normalize(inverseRotation * eye.getRotation());
        }
        for (auto& mount : m_cosmetics) {
            const auto& cosmetic = SceneManager::getSceneNode(mount.node);
            mount.offsetPosition = inverseRotation * (cosmetic.getPosition() - body.getPosition());
            mount.offsetRotation = glm::normalize(inverseRotation * cosmetic.getRotation());
        }
        m_eyeOffsetsReady = true;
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
    for (const auto& [name, joint] : m_joints) {
        const float limit = name.starts_with("MainBody.") ? 25.0f : 35.0f;
        PhysicsEngine::setJointLimits(joint, -limit, limit);
    }
    updateLegMotors();
}

void MainCharacter::updateLegMotors() {
    const float hipHoldingTorque = m_ragdoll ? 0.0f : 4.8f;
    const float kneeHoldingTorque = m_ragdoll ? 0.0f : 2.4f;
    for (const auto& [name, joint] : m_joints) {
        if (name.starts_with("MainBody."))
            PhysicsEngine::setJointTarget(joint, vector3df(0.0f), hipHoldingTorque);
        else
            PhysicsEngine::setJointTarget(joint, 0.0f, kneeHoldingTorque);
    }
}

void MainCharacter::toggleRagdoll() {
    m_ragdoll = !m_ragdoll;
    updateLegMotors();
}

void MainCharacter::teleport(vector3df destination) {
    SceneManager::getSceneNode(m_mainBody).as<ModelSceneNode>().setPosition(destination); // Wow...
}

void MainCharacter::simulate() {
    // Final pass: position the eyes and cosmetics from the chassis pose.
    if (!m_eyeOffsetsReady || !SceneManager::sceneNodeExists(m_mainBody)) return;
    const auto& body = SceneManager::getSceneNode(m_mainBody);
    const auto rotation = glm::normalize(body.getRotation());
    const auto position = body.getPosition();
    for (std::size_t i = 0; i < m_eyes.size(); ++i) {
        if (!SceneManager::sceneNodeExists(m_eyes[i])) continue;
        auto& eye = SceneManager::getSceneNode(m_eyes[i]);
        eye.setPosition(position + rotation * m_eyesOffsetPosition[i]);
        eye.setRotation(rotation * m_eyesOffsetRotation[i]);
    }
    for (const auto& mount : m_cosmetics) {
        if (!SceneManager::sceneNodeExists(mount.node)) continue;
        auto& cosmetic = SceneManager::getSceneNode(mount.node);
        cosmetic.setPosition(position + rotation * mount.offsetPosition);
        cosmetic.setRotation(rotation * mount.offsetRotation);
    }
}

void MainCharacter::destroy() {

}

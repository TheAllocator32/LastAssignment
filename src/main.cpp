/*
 * File: main.hpp
 *
 * Contains the sacred main function (it is so sacred we even forget about the Uppercase naming conventions)
 *
 * This file is part of Last Assignment - An athmospheric, physics-driven adventure about a forgotten autonomous physics project
 *
 * Copyright (c) 2026 Lucas G. (aka TheAllocator32)
 *
 * Licensed under the Apache License, Version 2.0.
 * See the LICENSE file in the project root for details.
 */

#include <Orka.hpp>
#include "dynamics/characters/MainCharacter.hpp"
#include <algorithm>
#include <vector>

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    OrkaEngine::init("LastAssignment");
    // Replace the empty default world before loading any physics bodies.
    PhysicsEngine::stopPhysicsThread();
    PhysicsEngine::destroyPhysicsWorld();
    PhysicsEngine::createPhysicsWorld("data/physics.world.whaleml");
    PhysicsEngine::startPhysicsThread();
    OrkaEngine::intro();

    Scene& testworld = Scene::create();
    testworld.loadFile("data/worlds/devtest/world.scene.whaleml");
    testworld.setPosition(vector3df(0, -1, 0));

    ThirdPersonCameraSceneNode& cam = ThirdPersonCameraSceneNode::create();
    cam.setFollowOffset(vector3df(0.0f, 0.1f, 0.0f));
    cam.setFollowDistance(0.6f);
    cam.setCollisionPadding(0.05f);
    cam.setFollowObject(0);
    cam.setCollisionEnabled(true);
    cam.setCollisionCheckInterval(1);

    bool cameraDragging = false;
    const auto cameraListener = InputHandler::addMouseEventListener([&cam, &cameraDragging](MouseEvent& event) {
        if (event.eventType == MET_BUTTON_LEFT_PRESSED) cameraDragging = true;
        if (event.eventType == MET_BUTTON_LEFT_RELEASED) cameraDragging = false;
        if (event.eventType != MET_MOVED || !cameraDragging) return;

        constexpr float sensitivity = 0.005f; // Radians per pixel.
        const float yaw = static_cast<float>(cam.getYAngle())
            - static_cast<float>(event.x - event.lastX) * sensitivity;
        const float pitch = static_cast<float>(cam.getXAngle())
            + static_cast<float>(event.y - event.lastY) * sensitivity;
        cam.setYAngle(radians(yaw));
        cam.setXAngle(radians(std::clamp(pitch, -1.4f, 1.4f)));
    });

    std::vector<MainCharacter> characters;
    const auto spawnListener = InputHandler::addMouseEventListener([&characters, &cam](MouseEvent& e) {
        if (e.eventType == MET_BUTTON_RIGHT_PRESSED) {
            auto& character = characters.emplace_back();
            character.setPath("data/characters/main/main.scene.whaleml");
            character.create();
            character.teleport(vector3df(0, 20, 0));
            cam.setFollowObject(characters[0].m_mainBody);
        }
    });
    const auto zoomListener = InputHandler::addKeyboardEventListener([&cam](KeyboardEvent& event) {
        if (event.eventType != KET_KEY_PRESSED) return;
        const bool zoomIn = event.key == '+' || event.key == '=';
        const bool zoomOut = event.key == '-';
        if (!zoomIn && !zoomOut) return;
        const float distance = cam.getFollowDistance() + (zoomIn ? -0.1f : 0.1f);
        cam.setFollowDistance(std::clamp(distance, 0.1f, 10.0f));
    });

    bool ragdollKeyDown = false;
    const auto ragdollListener = InputHandler::addKeyboardEventListener([&characters, &ragdollKeyDown](KeyboardEvent& event) {
        if (event.key != 'd') return;
        const bool pressed = event.eventType == KET_KEY_PRESSED;
        if (pressed && !ragdollKeyDown) {
            for (auto& character : characters) character.toggleRagdoll();
        }
        ragdollKeyDown = pressed;
    });
    OrkaEngine::setExternalUpdateFunction([&characters](float) {
        for (auto& character : characters) character.simulate();
    });

    PhysicsEngine::setSimulationSpeed(120);

    HardwareJudger::printToTerminal();

    while (Window::isOpen()) {
        float delta = Timing::getDelta("Main");
        OrkaEngine::update(delta);
    }

    OrkaEngine::setExternalUpdateFunction({});
    InputHandler::removeMouseEventListener(cameraListener);
    InputHandler::removeMouseEventListener(spawnListener);
    InputHandler::removeKeyboardEventListener(ragdollListener);
    InputHandler::removeKeyboardEventListener(zoomListener);
    OrkaEngine::deinit();
    return 0;
}

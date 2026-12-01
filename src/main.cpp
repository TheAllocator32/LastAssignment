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

    InputHandler::addMouseEventListener([](MouseEvent& e) {
        if(e.eventType == MET_BUTTON_RIGHT_PRESSED) {
            MainCharacter test;
            test.setPath("data/characters/main/main.scene.whaleml");
            test.create();
        }
    });

    OrbitCameraSceneNode& cam = OrbitCameraSceneNode::create();
    cam.setOrbitPoint(vector3df(0, -1, 0));
    cam.setOrbitDistance(0.1);
    cam.setOrbitHeight(0.3);
    cam.setOrbitSpeed(0.4);

    PhysicsEngine::setSimulationSpeed(480);

    HardwareJudger::printToTerminal();

    while (Window::isOpen()) {
        float delta = Timing::getDelta("Main");
        OrkaEngine::update(delta);
    }

    OrkaEngine::deinit();
    return 0;
}

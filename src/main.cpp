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

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    OrkaEngine::init("LastAssignment");
    OrkaEngine::intro();


    HardwareJudger::printToTerminal();

    while (Window::isOpen()) {
        float delta = Timing::getDelta("Main");
        OrkaEngine::update(delta);
    }

    OrkaEngine::deinit();
    return 0;
}

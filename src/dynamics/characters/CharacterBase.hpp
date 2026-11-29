/*
 * File: CharacterBase.hpp
 *
 * Contains the base class of all characters
 *
 * This file is part of Last Assignment - An athmospheric, physics-driven adventure about a forgotten autonomous physics project
 *
 * Copyright (c) 2026 Lucas G. (aka TheAllocator32)
 *
 * Licensed under the GNU General Public License, version 3
 * See the LICENSE file in the project root for details.
 */

#pragma once
#include <primitives/core/MathTypes.hpp>
#include <essentials/Identifier.hpp>

class Character {
public:
    virtual ~Character() = default;

    // Creates the Character, put any init logic there
    virtual void create() = 0;
    // Simulates the Character, put all frame-repetitive logic here
    virtual void simulate() = 0;
    // Destroys the Character, never used ingame but to safely deinit resources
    virtual void destroy() = 0;

protected:
    // Has to be updated repeatedly by the class
    vector3df m_mainPosition;
    quaternion m_mainRotation;
    Identifier id;
};
/*
 * File: MainCharacter.hpp
 *
 * Contains the Spider robot protagonist character
 *
 * This file is part of Last Assignment - An athmospheric, physics-driven adventure about a forgotten autonomous physics project
 *
 * Copyright (c) 2026 Lucas G. (aka TheAllocator32)
 *
 * Licensed under the GNU General Public License, version 3
 * See the LICENSE file in the project root for details.
 */

#pragma once
#include <vector>
#include <array>
#include <string_view>
#include <unordered_map>
#include "CharacterBase.hpp"

class MainCharacter final : public Character {
public:
    // Sets the path to the character .scene.whaleml file (we abuse Orka Scene as an import format here)
    inline void setPath(std::string_view path) { m_path = path; }

    // Loads the Characters file and processes it (blocking, run in loading thread)
    void create() override;
    // Called every frame
    void simulate() override;
    // Unloads all stuff
    void destroy() override;

private:
    // Both arrays the first index is the leg number 0-3, the second is the segment 0/1. So m_leftLegs[3][1] is LegL3S1
    std::array<std::array<Identifier, 2>, 4> m_leftLegs;
    std::array<std::array<Identifier, 2>, 4> m_rightLegs;
    // Eye 0 = L; Eye 1 = R
    std::array<Identifier, 2> m_eyes;
    // Everything apart the predefined 19 bodies.
    std::vector<Identifier> m_cosmetics;
    // Joints sorted per name (e.g. MainBody.LegL0S0)
    std::unordered_map<std::string, Identifier> m_joints;
    Identifier m_mainBody;
    Identifier m_sceneID;
    std::string m_path;
};
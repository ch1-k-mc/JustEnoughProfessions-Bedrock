// SPDX-License-Identifier: MIT
// Based on Mrbysco/JustEnoughProfessions (multi/26.3 @08ef47c, MIT), ported to C++ and modified.
// Copyright (c) 2020 Mrbysco
#pragma once

#include <string>
#include <vector>

#include "data/GameData.h"

namespace just_enough_professions::jei_plugin {

inline constexpr char const* kCategoryUid = "justenoughprofessions:professions";

bool registerAll(std::vector<data::Profession> const& professions, std::string& error);
void unregisterAll();

bool hasDrawCallback();

}

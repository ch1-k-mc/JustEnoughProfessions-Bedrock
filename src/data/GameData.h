// SPDX-License-Identifier: MIT
#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace just_enough_professions::data {

struct Profession {
    std::string              id;
    int                      variant = 0;
    std::string              nameKey;
    std::vector<std::string> jobSiteBlocks;
};

std::vector<std::pair<std::string, std::string>> readBrarchive(std::filesystem::path const& file);

std::filesystem::path gameDataDir();

std::vector<Profession> loadProfessions(std::string& error);

}

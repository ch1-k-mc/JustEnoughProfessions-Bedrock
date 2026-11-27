// SPDX-License-Identifier: MIT
#pragma once

#include <filesystem>
#include <string>

namespace just_enough_professions::util {

void setLangDir(std::filesystem::path dir);
std::string currentLanguage();
std::string tr(std::string const& key);
std::string gameTr(std::string const& key);

}

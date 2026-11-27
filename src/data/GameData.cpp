// SPDX-License-Identifier: MIT
#include "data/GameData.h"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <map>
#include <regex>
#include <sstream>

#include <Windows.h>

#include "nlohmann/json.hpp"

namespace just_enough_professions::data {

namespace {

using nlohmann::json;

std::string readFile(std::filesystem::path const& file) {
    std::ifstream in(file, std::ios::binary);
    if (!in) return {};
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

uint32_t u32(std::string const& b, size_t at) {
    uint32_t v = 0;
    std::memcpy(&v, b.data() + at, sizeof(v));
    return v;
}

std::vector<std::string> identifiersOf(std::string const& mcb) {
    std::vector<std::string> out;
    static std::regex const  id(R"(minecraft:[a-z0-9_]+)");
    for (auto it = std::sregex_iterator(mcb.begin(), mcb.end(), id); it != std::sregex_iterator(); ++it) out.push_back(it->str());
    return out;
}

}

std::vector<std::pair<std::string, std::string>> readBrarchive(std::filesystem::path const& file) {
    std::vector<std::pair<std::string, std::string>> out;
    std::string                                      b = readFile(file);
    if (b.size() < 16) return out;
    uint32_t const count = u32(b, 8);
    size_t const   start = 16 + static_cast<size_t>(count) * 256;
    if (start > b.size()) return out;
    for (uint32_t i = 0; i < count; ++i) {
        size_t const e   = 16 + static_cast<size_t>(i) * 256;
        size_t const len = static_cast<unsigned char>(b[e]);
        uint32_t     off = u32(b, e + 248), size = u32(b, e + 252);
        if (start + off + size > b.size()) continue;
        out.emplace_back(b.substr(e + 1, std::min<size_t>(len, 247)), b.substr(start + off, size));
    }
    return out;
}

std::filesystem::path gameDataDir() {
    wchar_t buf[MAX_PATH]{};
    ::GetModuleFileNameW(nullptr, buf, MAX_PATH);
    return std::filesystem::path(buf).parent_path() / "data";
}

std::vector<Profession> loadProfessions(std::string& error) {
    auto const packs = gameDataDir() / "behavior_packs";

    json villager;
    for (auto& [name, body] : readBrarchive(packs / "vanilla" / "__brarchive" / "entities.brarchive")) {
        if (name == "villager_v2.json") villager = json::parse(body, nullptr, false);
    }
    if (!villager.is_object()) {
        error = "cannot read villager_v2.json";
        return {};
    }
    std::map<std::string, Profession> byId;
    auto const& groups = villager["minecraft:entity"].value("component_groups", json::object());
    for (auto const& [group, comps] : groups.items()) {
        auto const& dweller = comps.value("minecraft:dweller", json::object());
        std::string id      = dweller.value("preferred_profession", std::string());
        if (id.empty()) continue;
        Profession p;
        p.id      = id;
        p.variant = comps.value("minecraft:variant", json::object()).value("value", 0);
        p.nameKey = comps.value("minecraft:economy_trade_table", json::object()).value("display_name", std::string());
        byId[id]  = std::move(p);
    }

    for (auto& [name, body] : readBrarchive(packs / "experimental_poi" / "__brarchive" / "poi" / "blocks.brarchive")) {
        auto ids = identifiersOf(body);
        auto tag = std::find(ids.begin(), ids.end(), "minecraft:acquirable_job_site");
        if (ids.size() < 3 || tag == ids.end()) continue;
        std::string profession = ids[1].substr(std::strlen("minecraft:"));
        auto        it         = byId.find(profession);
        if (it == byId.end()) continue;
        for (auto b = ids.begin() + 2; b != tag; ++b) {
            if (std::find(it->second.jobSiteBlocks.begin(), it->second.jobSiteBlocks.end(), *b) == it->second.jobSiteBlocks.end()) {
                it->second.jobSiteBlocks.push_back(*b);
            }
        }
    }

    std::vector<Profession> out;
    for (auto& [id, p] : byId) out.push_back(std::move(p));
    if (out.empty()) error = "no professions found";
    return out;
}

}

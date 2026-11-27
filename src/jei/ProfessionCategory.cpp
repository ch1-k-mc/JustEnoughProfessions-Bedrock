// SPDX-License-Identifier: MIT
// Based on Mrbysco/JustEnoughProfessions (multi/26.3 @08ef47c, MIT), ported to C++ and modified.
// Copyright (c) 2020 Mrbysco
#include "jei/ProfessionCategory.h"

#include <chrono>
#include <cmath>
#include <map>

#include <Windows.h>

#include "nlohmann/json.hpp"

#include "jei/JeiApi.h"

#include "ll/api/mod/NativeMod.h"

#include "mc/client/game/ClientInstance.h"
#include "mc/client/renderer/screen/MinecraftUIRenderContext.h"

#include "render/VillagerCache.h"
#include "util/Lang.h"

namespace just_enough_professions::jei_plugin {

namespace {

using nlohmann::json;

constexpr int      kWidth     = 72;
constexpr int      kHeight    = 62;
constexpr int      kSlotX     = 56;
constexpr int      kSlotY     = 23;
constexpr int      kNameWidth = 74;
constexpr unsigned kNameColor = 0xFF080808u;

std::map<std::string, data::Profession> gProfessions;
bool                                    gCallbacks = false;
bool gHasClip = false;

bool jeiExports(char const* name) {
    HMODULE dll = ::GetModuleHandleW(L"JustEnoughItems.dll");
    return dll && ::GetProcAddress(dll, name) != nullptr;
}

std::string displayName(data::Profession const& p) {
    if (p.nameKey.empty()) return p.id;
    return util::gameTr(p.nameKey);
}

std::string professionName(data::Profession const& p) { return "minecraft:" + p.id; }

int scrollOffset(int textWidth) {
    int const overflow = textWidth - kNameWidth;
    if (overflow <= 0) return 0;
    double const t      = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    double const period = std::max(overflow * 0.5, 3.0);
    double const phase  = std::sin((3.14159265358979 / 2) * std::cos((3.14159265358979 * 2) * t / period)) / 2.0 + 0.5;
    return static_cast<int>(phase * overflow);
}

void onDraw(void*, char const*, char const* data, jei_draw_api const* api, int mouseX, int mouseY) {
    auto it = gProfessions.find(data ? data : "");
    if (it == gProfessions.end() || !api) return;
    auto& client  = *static_cast<ClientInstance*>(api->clientInstance);
    auto& context = *static_cast<MinecraftUIRenderContext*>(api->uiRenderContext);

    if (Actor* villager = render::getVillagerEntity(client, it->second.variant)) {
        render::renderVillager(
            context,
            client,
            static_cast<float>(api->originX + 26),
            static_cast<float>(api->originY + kHeight),
            25.0f,
            static_cast<float>(api->originX + mouseX),
            static_cast<float>(api->originY + mouseY),
            *villager
        );
    }

    bool const        shift = (::GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
    std::string const text  = shift ? professionName(it->second) : displayName(it->second);
    int const         width = api->textWidth(api->handle, text.c_str());
    if (gHasClip) api->clip(api->handle, 0, 0, kNameWidth, 9);
    api->text(api->handle, text.c_str(), -scrollOffset(width), 0, kNameColor, false);
    if (gHasClip) api->clip(api->handle, 0, 0, 0, 0);
}

}

bool hasDrawCallback() { return gCallbacks; }

bool registerAll(std::vector<data::Profession> const& professions, std::string& error) {
    auto& jei = jei::Api::get();
    if (!jei.recipesAvailable()) {
        error = "JustEnoughItems not found";
        return false;
    }
    gProfessions.clear();
    for (auto const& p : professions) gProfessions[p.id] = p;

    gHasClip = jeiExports("jei_set_category_hidden");
    auto const iconPath = (ll::mod::NativeMod::current()->getModDir() / "assets" / "textures" / "gui" / "profession_icon.png").generic_u8string();
    json category = {
        {"uid",         kCategoryUid                                                                                               },
        {"title",       util::tr("justenoughprofessions.professions.title")                                                        },
        {"width",       kWidth                                                                                                     },
        {"height",      kHeight                                                                                                    },
        {"icon",        "minecraft:villager_spawn_egg"                                                                             },
        {"iconTexture", {{"path", std::string(iconPath.begin(), iconPath.end())}, {"u0", 0.0}, {"v0", 0.0}, {"u1", 16.0 / 256}, {"v1", 16.0 / 256}}},
        {"slots",       json::array({{{"role", "output"}, {"x", kSlotX}, {"y", kSlotY}, {"background", "standard"}}})              }
    };
    if (!jei.registerRecipeCategory(category.dump())) {
        error = "failed to register the category: " + jei.lastError();
        return false;
    }

    jei_category_callbacks cb{};
    cb.draw    = &onDraw;
    gCallbacks = jei.setCategoryCallbacks(kCategoryUid, &cb, nullptr);

    json recipes = json::array();
    for (auto const& p : professions) {
        if (p.jobSiteBlocks.empty()) continue;
        json recipe = {
            {"id",    std::string("justenoughprofessions:") + p.id},
            {"slots", json::array({p.jobSiteBlocks})              },
            {"data",  p.id                                        }
        };
        if (!gCallbacks) recipe["texts"] = json::array({{{"text", displayName(p)}, {"x", 0}, {"y", 0}, {"color", "#080808"}}});
        recipes.push_back(std::move(recipe));
    }
    if (!jei.addRecipes(kCategoryUid, recipes.dump())) {
        error = "failed to register the recipes: " + jei.lastError();
        return false;
    }

    jei.addRecipeCatalyst(kCategoryUid, "minecraft:emerald");
    jei.addRecipeCatalyst(kCategoryUid, "minecraft:villager_spawn_egg");
    return true;
}

void unregisterAll() {
    jei::Api::get().removeRecipeCategory(kCategoryUid);
    gProfessions.clear();
}

}

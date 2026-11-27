// SPDX-License-Identifier: MIT
// Based on Mrbysco/JustEnoughProfessions (multi/26.3 @08ef47c, MIT), ported to C++ and modified.
// Copyright (c) 2020 Mrbysco
#pragma once

class Actor;
class ClientInstance;
class MinecraftUIRenderContext;

namespace just_enough_professions::render {

Actor* getVillagerEntity(ClientInstance& client, int variant);
void   clearCache();

void renderVillager(MinecraftUIRenderContext& context, ClientInstance& client, float x, float y, float scale, float mouseX, float mouseY, Actor& villager);

}

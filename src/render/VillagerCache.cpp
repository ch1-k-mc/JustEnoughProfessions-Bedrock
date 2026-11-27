// SPDX-License-Identifier: MIT
// Based on Mrbysco/JustEnoughProfessions (multi/26.3 @08ef47c, MIT), ported to C++ and modified.
// Copyright (c) 2020 Mrbysco
#include "render/VillagerCache.h"

#include <cmath>
#include <optional>

#include <glm/gtc/matrix_transform.hpp>

#include "mc/deps/ecs/gamerefs_entity/GameRefsEntity.h"

#include "mc/client/game/ClientInstance.h"
#include "mc/client/gui/screens/ScreenContext.h"
#include "mc/client/multiplayer/ClientLevel.h"
#include "mc/client/player/LocalPlayer.h"
#include "mc/client/renderer/BaseActorRenderContext.h"
#include "mc/client/renderer/actor/ActorRenderDispatcher.h"
#include "mc/client/renderer/screen/MinecraftUIRenderContext.h"
#include "mc/deps/core/math/Vec2.h"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/renderer/Camera.h"
#include "mc/deps/renderer/MatrixStack.h"
#include "mc/entity/components/SynchedActorDataComponent.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorDataIDs.h"
#include "mc/world/actor/ActorDefinitionIdentifier.h"
#include "mc/world/actor/ActorFactory.h"
#include "mc/world/actor/DataItem.h"
#include "mc/world/actor/DataItem2.h"
#include "mc/world/actor/SynchedActorData.h"
#include "mc/world/level/Level.h"

namespace just_enough_professions::render {

namespace {
std::optional<OwnerPtr<EntityContext>> gCachedVillager;

void setVariant(Actor& actor, int variant) {
    auto&      items = actor.mEntityData->mData->mData->mItemsArray.get();
    auto const id    = static_cast<ushort>(ActorDataIDs::Variant);
    if (items.size() <= id) items.resize(id + 1);
    if (!items[id] || !items[id]->setData(int{variant})) items[id] = DataItem::create(id, int{variant});
}
}

Actor* getVillagerEntity(ClientInstance& client, int variant) {
    if (!gCachedVillager) {
        auto* level  = client.getLevel();
        auto* player = client.getLocalPlayer();
        if (!level || !player) return nullptr;
        gCachedVillager.emplace(level->getActorFactory().clientCreateDisplayActor(
            ActorDefinitionIdentifier("minecraft:villager_v2"),
            player,
            player->getPosition(),
            Vec2{0, 0}
        ));
        Actor* created = gCachedVillager->tryUnwrap<Actor>().as_ptr();
        if (!created) return nullptr;
        created->setDimension(player->mDimension);
        created->mLevel = player->mLevel;
    }
    Actor* villager = gCachedVillager->tryUnwrap<Actor>().as_ptr();
    if (villager && villager->getVariant() != variant) setVariant(*villager, variant);
    return villager;
}

void clearCache() { gCachedVillager.reset(); }

void renderVillager(MinecraftUIRenderContext& context, ClientInstance& client, float x, float y, float scale, float , float , Actor& villager) {

    ScreenContext&         sc = context.mScreenContext;
    BaseActorRenderContext rc(sc, client, client.getMinecraftGame());
    mce::Camera&           camera = sc.camera;
    auto                   ref    = camera.worldMatrixStack->push(false);
    auto&                  m      = camera.worldMatrixStack->getTop()._m.get();
    m = glm::translate(m, glm::vec3(x, y, 0.0f));
    m = glm::translate(m, glm::vec3(0.0f, 0.0f, -50.0f));
    m = glm::scale(m, glm::vec3(scale, -scale, scale * 0.05f));
    m = glm::rotate(m, glm::radians(15.0f), glm::vec3(1, 0, 0));
    m = glm::rotate(m, glm::radians(30.0f), glm::vec3(0, 1, 0));
    rc.mEntityRenderDispatcher->render(rc, villager, Vec3{0, 0, 0}, Vec3{0, 0, 0}, Vec2{0, 0}, true);
}

}

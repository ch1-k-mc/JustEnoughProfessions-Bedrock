// SPDX-License-Identifier: MIT
#include "mod/JustEnoughProfessions.h"

#include "ll/api/event/EventBus.h"
#include "ll/api/event/client/ClientExitLevelEvent.h"
#include "ll/api/event/client/ClientJoinLevelEvent.h"
#include "ll/api/mod/RegisterHelper.h"

#include "data/GameData.h"
#include "jei/ProfessionCategory.h"
#include "render/VillagerCache.h"
#include "util/Lang.h"

namespace just_enough_professions {

namespace {
std::vector<data::Profession> gProfessions;
ll::event::ListenerPtr        gJoin;
ll::event::ListenerPtr        gExit;
}

JustEnoughProfessions& JustEnoughProfessions::getInstance() {
    static JustEnoughProfessions instance;
    return instance;
}

bool JustEnoughProfessions::load() { return true; }

bool JustEnoughProfessions::enable() {
    auto& logger = getSelf().getLogger();
    util::setLangDir(getSelf().getModDir() / "assets" / "lang");

    std::string error;
    gProfessions = data::loadProfessions(error);
    if (gProfessions.empty()) {
        logger.error("Cannot read the villager professions: {}", error);
        return true;
    }
    size_t withJobSite = 0;
    for (auto const& p : gProfessions) withJobSite += p.jobSiteBlocks.empty() ? 0 : 1;
    logger.info("Loaded {} professions ({} with a job site)", gProfessions.size(), withJobSite);

    auto& bus = ll::event::EventBus::getInstance();
    gJoin     = bus.emplaceListener<ll::event::ClientJoinLevelEvent>([](ll::event::ClientJoinLevelEvent&) {
        std::string err;
        auto&       log = JustEnoughProfessions::getInstance().getSelf().getLogger();
        if (jei_plugin::registerAll(gProfessions, err)) {
            log.info("Registered the JEI category (draw callback: {})", jei_plugin::hasDrawCallback() ? "yes" : "no");
        } else {
            log.warn("Cannot register with JEI: {}", err);
        }
    });
    gExit = bus.emplaceListener<ll::event::ClientExitLevelEvent>([](ll::event::ClientExitLevelEvent&) { render::clearCache(); });
    return true;
}

bool JustEnoughProfessions::disable() {
    auto& bus = ll::event::EventBus::getInstance();
    if (gJoin) bus.removeListener(gJoin);
    if (gExit) bus.removeListener(gExit);
    gJoin.reset();
    gExit.reset();
    jei_plugin::unregisterAll();
    render::clearCache();
    return true;
}

}

LL_REGISTER_MOD(just_enough_professions::JustEnoughProfessions, just_enough_professions::JustEnoughProfessions::getInstance());

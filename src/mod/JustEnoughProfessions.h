// SPDX-License-Identifier: MIT
#pragma once

#include "ll/api/mod/NativeMod.h"

namespace just_enough_professions {

class JustEnoughProfessions {

public:
    static JustEnoughProfessions& getInstance();

    JustEnoughProfessions() : mSelf(*ll::mod::NativeMod::current()) {}

    [[nodiscard]] ll::mod::NativeMod& getSelf() const { return mSelf; }

    bool load();

    bool enable();

    bool disable();

private:
    ll::mod::NativeMod& mSelf;
};

}

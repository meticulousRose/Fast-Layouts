#pragma once
#include <Geode/loader/EventExport.hpp>
#include "Geode/loader/Mod.hpp"

#undef MY_MOD_ID
#define MY_MOD_ID "metrose.fast-layouts"

namespace fl::cheats {
    GEODE_EVENT_EXPORT(void, registerMod, (const geode::Mod* mod = geode::Mod::get()), (mod));
    GEODE_EVENT_EXPORT(void, unregisterMod, (const geode::Mod* mod = geode::Mod::get()), (mod));
    GEODE_EVENT_EXPORT(bool, isModRegistered, (const geode::Mod* mod = geode::Mod::get()), (mod));
}

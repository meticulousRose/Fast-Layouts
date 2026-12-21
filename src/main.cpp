#include <Geode/modify/GJGameLevel.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "includes.hpp"

import OptionsAPI;
import Manager;
static auto& mgr = Manager::get();

class $modify(FLGameLevel, GJGameLevel) {
    struct Fields {
        bool m_layoutMode;
    };
};

class $modify(PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        mgr.setState(as<FLGameLevel*>(level)->m_fields->m_layoutMode);
        return PlayLayer::init(level, dontCreateObjects);
    }
};

$on_mod(Loaded) {
    OptionsAPI::addPreLevelSetting<bool>(
        "Layout Mode", "layout-mode"_spr,
        [](GJGameLevel* level) {
            as<FLGameLevel*>(level)->m_fields->m_layoutMode =
                !as<FLGameLevel*>(level)->m_fields->m_layoutMode;
        },
        [](GJGameLevel* level) {
            return as<FLGameLevel*>(level)->m_fields->m_layoutMode;
        },
        "Activates layout mode");
}

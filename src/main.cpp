#include "includes.hpp"

import Styling;
import OptionsAPI;
import FLGameLevel;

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

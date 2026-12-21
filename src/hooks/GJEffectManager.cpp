#include <Geode/modify/GJEffectManager.hpp>
#include "../includes.hpp"

import Manager;
static auto& mgr = Manager::get();

class $modify(GJEffectManager) {
    void updateEffects(f32 dt) {
        if(mgr.isEnabled()) {
            if(getModSetting<bool, "color-override">()) {
                m_pulseEffectMap.clear();
                m_pulseEffectVector.clear();
            }
            m_opacityEffectMap.clear();
        }

        GJEffectManager::updateEffects(dt);
    }
};

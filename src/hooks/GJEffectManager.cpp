#include <Geode/modify/GJEffectManager.hpp>
#include "../includes.hpp"

import Manager;

class $modify(GJEffectManager) {
    void updateEffects(float dt) {
        if(Manager::get().isEnabled()) {
            m_pulseEffectMap.clear();
            m_pulseEffectVector.clear();
            m_opacityEffectMap.clear();
        }

        GJEffectManager::updateEffects(dt);
    }
};

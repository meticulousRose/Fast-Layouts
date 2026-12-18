#include <Geode/modify/PlayLayer.hpp>
#include "../includes.hpp"

import Manager;

class $modify(PlayLayer) {
    void addObject(GameObject* obj) {
        if(Manager::get().isEnabled()) {
            obj->m_isHide              = false;
            obj->m_isDontFade          = true;
            obj->m_isDontEnter         = true;
            obj->m_hasNoGlow           = true;
            obj->m_detailUsesHSV       = false;
            obj->m_baseUsesHSV         = false;
            obj->m_usesAudioScale      = false;
            obj->m_hasNoParticles      = true;
            obj->m_hasParticles        = false;
        }

        PlayLayer::addObject(obj);
    }
};

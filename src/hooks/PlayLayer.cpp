#include <Geode/modify/PlayLayer.hpp>
#include "../includes.hpp"

import Manager;

class $modify(PlayLayer) {
    void addObject(GameObject* obj) {
        if(Manager::get().isEnabled()) {
            if(const auto color = obj->getMainColor()) {
                color->m_colorID         = 1004;
                color->m_usesCustomBlend = false;
            }
            if(const auto color = obj->getSecondaryColor()) {
                color->m_colorID         = 1004;
                color->m_usesCustomBlend = false;
            }
            obj->m_isHide         = false;
            obj->m_isDontFade     = true;
            obj->m_isDontEnter    = true;
            obj->m_hasNoGlow      = true;
            obj->m_detailUsesHSV  = false;
            obj->m_baseUsesHSV    = false;
            obj->m_usesAudioScale = false;
            obj->m_hasNoParticles = true;
            obj->m_hasParticles   = false;
        }

        PlayLayer::addObject(obj);

        if(obj && m_effectManager)
            if(const auto sprite = m_effectManager->getColorSprite(1004)) {
                if(obj->m_mainActionSprite)
                    obj->m_mainActionSprite = sprite;
                if(obj->m_detailActionSprite)
                    obj->m_detailActionSprite = sprite;
            }
    }
};

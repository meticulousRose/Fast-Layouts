#include <Geode/modify/PlayLayer.hpp>
#include "../includes.hpp"

import Manager;
import Boost.Unordered;

using namespace boost::unordered;

class $modify(PlayLayer) {
    void addObject(GameObject* obj) {
        if(Manager::get().isEnabled()) {
            if(const auto id = obj->m_objectID; (id >= 2903 && id <= 2924) ||
                (id >= 15 && id <= 17) || id == 1612 || id == 32 ||
                id == 1818 || id == 899 || id == 3608 || id == 1520)
                return; // disable some effects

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

        if(m_effectManager && Manager::get().isEnabled())
            if(const auto sprite = m_effectManager->getColorSprite(1004))
                switch(obj->m_objectID) {
                    case 918:
                    case 919:
                    case 1327:
                    case 1328:
                    case 1584:
                    case 2012:
                        if(obj->m_mainActionSprite)
                            obj->m_mainActionSprite = sprite;
                        if(obj->m_detailActionSprite)
                            obj->m_detailActionSprite = sprite;
                        break;
                    default:
                        obj->m_activeMainColorID   = -1;
                        obj->m_activeDetailColorID = -1;
                        break;
                }
    }

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        if(Manager::get().isEnabled())
            this->toggleBGEffectVisibility(false);
    }
};

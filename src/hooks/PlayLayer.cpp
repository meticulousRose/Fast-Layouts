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
                id == 1818 || id == 899 || id == 3608 || id == 1520 ||
                id == 3010)
                return; // disable some effects

            obj->m_activeMainColorID   = -1;
            obj->m_activeDetailColorID = -1;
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

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        if(Manager::get().isEnabled())
            this->toggleBGEffectVisibility(false);
    }
};

#include <Geode/modify/PlayLayer.hpp>
#include "../includes.hpp"

import Manager;

class $modify(PlayLayer) {
    void addObject(GameObject* obj) {
        if(Manager::get().isEnabled())
            obj->m_hasNoGlow = true;

        PlayLayer::addObject(obj);
    }
};

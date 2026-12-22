#include <Geode/modify/LevelEditorLayer.hpp>
#include "../includes.hpp"

import Manager;
static auto& mgr = Manager::get();

class $modify(LevelEditorLayer) {
    bool init(GJGameLevel* level, bool noUI) {
        if(!LevelEditorLayer::init(level, noUI))
            return false;
        if(!mgr.isEnabled())
            return true;

        for(auto* obj : CCArrayExt<GameObject*>(m_objects))
            if(obj && obj->_realOpacity != 255)
                obj->setOpacity(255);

        return true;
    }
};

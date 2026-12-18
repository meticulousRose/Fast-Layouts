#include <Geode/modify/LevelEditorLayer.hpp>
#include "../includes.hpp"

class $modify(LevelEditorLayer) {
    bool init(GJGameLevel* level, bool noUI) {
        if(!LevelEditorLayer::init(level, noUI))
            return false;

        for(auto* obj : CCArrayExt<GameObject*>(m_objects))
            obj->setOpacity(255);

        return true;
    }
};

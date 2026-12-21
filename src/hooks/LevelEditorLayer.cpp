#include <Geode/modify/LevelEditorLayer.hpp>
#include "../includes.hpp"

import Manager;
static auto& mgr = Manager::get();

class $modify(LevelEditorLayer) {
    bool init(GJGameLevel* level, bool noUI) {
        if(!LevelEditorLayer::init(level, noUI))
            return false;

        if(mgr.isEnabled()) {
            auto task = runtime().spawnBlocking<std::vector<GameObject*>>(
                [m_objects = m_objects] {
                    std::vector<GameObject*> objects;
                    if(m_objects && m_objects->data) {
                        const auto count = m_objects->data->num;
                        const std::span arr(reinterpret_cast<GameObject**>(
                                                m_objects->data->arr),
                            count);

                        for(GameObject* obj : arr)
                            if(obj && obj->getOpacity() != 255)
                                objects.push_back(obj);
                    }
                    return objects;
                });

            async::spawn(
                std::move(task), [](const std::vector<GameObject*>& objects) {
                    for(auto& obj : objects)
                        obj->setOpacity(255);
                });
        }

        return true;
    }
};

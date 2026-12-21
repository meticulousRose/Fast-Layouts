#include <Geode/modify/AnimatedGameObject.hpp>
#include "../includes.hpp"

import Manager;
static auto& mgr = Manager::get();

class $modify(AnimatedGameObject) {
    void setObjectColor(const ccColor3B& color) {
        if(mgr.isEnabled())
            return AnimatedGameObject::setObjectColor(
                getModSetting<ccColor3B, "obj-color">());

        AnimatedGameObject::setObjectColor(color);
    }

    void setChildColor(const ccColor3B& color) {
        if(mgr.isEnabled())
            return AnimatedGameObject::setChildColor(
                getModSetting<ccColor3B, "obj-color">());

        AnimatedGameObject::setChildColor(color);
    }
};

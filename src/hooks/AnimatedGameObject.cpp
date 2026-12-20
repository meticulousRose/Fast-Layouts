#include <Geode/modify/AnimatedGameObject.hpp>
#include "../includes.hpp"

import Manager;

class $modify(AnimatedGameObject) {
    void setObjectColor(const ccColor3B& color) {
        if(Manager::get().isEnabled())
            return AnimatedGameObject::setObjectColor(
                getModSetting<ccColor3B, "obj-color">());

        AnimatedGameObject::setObjectColor(color);
    }

    void setChildColor(const ccColor3B& color) {
        if(Manager::get().isEnabled())
            return AnimatedGameObject::setChildColor(
                getModSetting<ccColor3B, "obj-color">());

        AnimatedGameObject::setChildColor(color);
    }
};

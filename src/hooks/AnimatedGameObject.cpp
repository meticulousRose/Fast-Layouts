#include <Geode/modify/AnimatedGameObject.hpp>
#include "../includes.hpp"

import Manager;
static auto& mgr = Manager::get();

class $modify(AnimatedGameObject) {
    void setObjectColor(const ccColor3B& color) {
        if(!mgr.isEnabled() || fl::helper::shouldKeepColor(this) ||
            !getModSetting<bool, "color-override">())
            return AnimatedGameObject::setObjectColor(color);

        AnimatedGameObject::setObjectColor(
            getModSetting<ccColor3B, "obj-color">());
    }

    void setChildColor(const ccColor3B& color) {
        if(!mgr.isEnabled() || fl::helper::shouldKeepColor(this) ||
            !getModSetting<bool, "color-override">())
            return AnimatedGameObject::setChildColor(color);

        AnimatedGameObject::setChildColor(
            getModSetting<ccColor3B, "obj-color">());
    }
};

#include <Geode/modify/GJBaseGameLayer.hpp>
#include "../includes.hpp"

import Manager;

class $modify(GJBaseGameLayer) {
    void updateColor(ccColor3B& color, float fadeTime, int colorID,
        bool blending, float opacity, ccHSVValue& copyHSV, int colorIDToCopy,
        bool copyOpacity, EffectGameObject* callerObject, int unk1, int unk2) {

        if(Manager::get().isEnabled())
            return;

        GJBaseGameLayer::updateColor(color, fadeTime, colorID, blending,
            opacity, copyHSV, colorIDToCopy, copyOpacity, callerObject, unk1,
            unk2);
    }

    void createBackground(int background) {
        if(Manager::get().isEnabled())
            return GJBaseGameLayer::createBackground(
                getModSetting<i64, "level-bg">());
        GJBaseGameLayer::createBackground(background);
    }

    void createMiddleground(int id) {
        if(!Manager::get().isEnabled())
            GJBaseGameLayer::createMiddleground(id);
    }

    void createGroundLayer(int ground, int line) {
        if(Manager::get().isEnabled()) {
            ground = getModSetting<i64, "level-g">();
            line   = getModSetting<i64, "level-line">();
        }
        GJBaseGameLayer::createGroundLayer(ground, line);
    }
};

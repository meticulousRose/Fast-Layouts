#include <Geode/modify/GJBaseGameLayer.hpp>
#include "../includes.hpp"

import Manager;

class $modify(GJBaseGameLayer) {
    template <int ID, string::ConstexprString Key>
    struct ColorSetting {
        static constexpr int id   = ID;
        static constexpr auto key = Key;
    };

    void updateColor(cocos2d::ccColor3B& color, float fadeTime, int colorID,
        bool blending, float opacity, cocos2d::ccHSVValue& copyHSV,
        int colorIDToCopy, bool copyOpacity, EffectGameObject* callerObject,
        int unk1, int unk2) {

        if(Manager::get().isEnabled()) {
            static constexpr std::tuple<ColorSetting<1000, "bg-color">,
                ColorSetting<1001, "g1-color">,
                ColorSetting<1002, "line-color">,
                ColorSetting<1004, "obj-color">, ColorSetting<1009, "g2-color">,
                ColorSetting<1013, "mg1-color">,
                ColorSetting<1014, "mg2-color">>
                colorPairs;

            std::apply(
                [&](auto... pair) {
                    ((colorID == pair.id
                             ? (color = getModSetting<ccColor3B, pair.key>(),
                                   true)
                             : false) ||
                        ...);
                },
                colorPairs);
        }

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
            GJBaseGameLayer::createBackground(id);
    }

    void createGroundLayer(int ground, int line) {
        if(Manager::get().isEnabled())
            return GJBaseGameLayer::createGroundLayer(
                getModSetting<i64, "level-g">(),
                getModSetting<i64, "level-line">());
        GJBaseGameLayer::createGroundLayer(ground, line);
    }
};

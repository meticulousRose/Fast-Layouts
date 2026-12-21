#include <Geode/modify/GJBaseGameLayer.hpp>
#include "../includes.hpp"

import Manager;

class $modify(GJBaseGameLayer) {
    void updateColor(ccColor3B& color, f32 fadeTime, i32 colorID, bool blending,
        f32 opacity, ccHSVValue& copyHSV, i32 colorIDToCopy, bool copyOpacity,
        EffectGameObject* callerObject, i32 unk1, i32 unk2) {

        if(Manager::get().isEnabled())
            return;

        GJBaseGameLayer::updateColor(color, fadeTime, colorID, blending,
            opacity, copyHSV, colorIDToCopy, copyOpacity, callerObject, unk1,
            unk2);
    }

    // clang-format off
    void loadLevelSettings() {
        if(m_levelSettings && Manager::get().isEnabled()) {
            m_levelSettings->m_backgroundIndex =
                getModSetting<i64, "level-bg">();
            m_levelSettings->m_groundIndex =
                getModSetting<i64, "level-g">();
            m_levelSettings->m_groundLineIndex =
                getModSetting<i64, "level-line">();
            m_levelSettings->m_middleGroundIndex = 0;
        }

        GJBaseGameLayer::loadLevelSettings();
    }
    // clang-format on

    void addToGroups(GameObject* obj, bool duplicateTrigger) {
        if(Manager::get().getTrigger() == obj) {
            obj->m_outerSectionIndex = Manager::get().getSectionIndex();
            GJBaseGameLayer::addToSection(obj);
            Manager::get().setTriggerVars(nullptr);
        }

        GJBaseGameLayer::addToGroups(obj, duplicateTrigger);
    }
};

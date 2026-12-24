#include <Geode/modify/GameObject.hpp>
#include "../includes.hpp"

import Manager;
static auto& mgr = Manager::get();

class $modify(FLGameObject, GameObject) {
    struct Fields {
        bool bypassOpacity{};
        bool modLock{};
    };

    void setOpacity(u8 opacity) {
        if(!mgr.isEnabled())
            return GameObject::setOpacity(opacity);

        m_opacityMod  = 1.0;
        m_opacityMod2 = 1.0;

        const auto fields = m_fields.self();
        if(fields->bypassOpacity && !fields->modLock)
            return;

        if(!fields->bypassOpacity && m_objectID != 44) {
            if(fl::helper::isScaledPortal(this))
                opacity = 255 * getModSetting<f64, "scaled-portal-opacity">();
            else if(fl::helper::isPortalRelated(this))
                opacity = 255 * getModSetting<f64, "portal-opacity">();
            else
                opacity = 255 * getModSetting<f64, "obj-opacity">();
        }

        GameObject::setOpacity(opacity);
    }

    bool shouldBlendColor(GJSpriteColor* color, bool mainColor) {
        if(mgr.isEnabled())
            return false;

        return GameObject::shouldBlendColor(color, mainColor);
    }

    void addGlow(std::string p0) {
        if(!mgr.isEnabled())
            return GameObject::addGlow(std::move(p0));

        if(fl::helper::isDecoration(this)) {
            m_isHide = true;
            return;
        }

        m_isHide         = false;
        m_isDontFade     = true;
        m_isDontEnter    = true;
        m_hasNoGlow      = true;
        m_detailUsesHSV  = false;
        m_baseUsesHSV    = false;
        m_usesAudioScale = false;
        m_hasNoParticles = true;
        m_hasParticles   = false;

        if(m_classType != GameObjectClassType::Game &&
            m_classType != GameObjectClassType::Smart)
            if(auto* obj = as<EnhancedGameObject*>(as<GameObject*>(this))) {
                obj->m_disableRotation          = true;
                obj->m_singleFrame              = 1;
                obj->m_animationRandomizedStart = false;
            }
    }

    void setObjectColor(const ccColor3B& color) {
        if(!mgr.isEnabled())
            return GameObject::setObjectColor(color);

        if(m_objectID == 38)
            if(auto res = fl::helper::getObjectByUniqueID(m_uniqueID - 1))
                if(const auto& parent = as<FLGameObject&>(res.unwrap());
                    parent.m_isNoTouch) {
                    const auto fields = m_fields.self();

                    fields->bypassOpacity = true;
                    fields->modLock       = true;
                    this->setOpacity(0);
                    fields->modLock = false;
                }

        const auto finalColor = fl::helper::shouldKeepColor(this) ||
                !getModSetting<bool, "color-override">()
            ? color
            : getModSetting<ccColor3B, "obj-color">();

        GameObject::setObjectColor(finalColor);
    }

    void setChildColor(const ccColor3B& color) {
        if(!mgr.isEnabled() || !getModSetting<bool, "color-override">() ||
            fl::helper::shouldKeepColor(this))
            return GameObject::setChildColor(color);

        GameObject::setChildColor(getModSetting<ccColor3B, "obj-color">());
    }

    void customSetup() override {
        if(!mgr.isEnabled() ||
            !getModSetting<bool, "special-block-visibility">())
            return GameObject::customSetup();

        const bool editorEnabled = m_editorEnabled;
        const i32 id             = m_objectID;
        m_editorEnabled = editorEnabled || fl::helper::isSpecialBlock(id);

        GameObject::customSetup();
        m_editorEnabled = editorEnabled;
    }
};

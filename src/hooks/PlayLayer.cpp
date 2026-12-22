#include <Geode/modify/PlayLayer.hpp>
#include "../includes.hpp"

import Manager;
static auto& mgr = Manager::get();

class $modify(PlayLayer) {
    void addObject(GameObject* obj) {
        if(!mgr.isEnabled())
            return PlayLayer::addObject(obj);

        if(isEffectObj(as<fl::helper::ObjIDs>(obj->m_objectID)))
            return; // disable some effects

        if(getModSetting<bool, "special-block-visibility">() &&
            isSpecialBlock(as<fl::helper::ObjIDs>(obj->m_objectID)) &&
            !as<EffectGameObject*>(obj)->m_isTouchTriggered) {
            const auto letter = [obj] -> std::string {
                switch(obj->m_objectID) {
                    case 1755:
                        return "D";
                    case 1813:
                        return "J";
                    case 1829:
                        return "S";
                    case 1859:
                        return "H";
                    case 2866:
                        return "F";
                    default:
                        return "";
                }
            }();

            if(letter != "") {
                auto* label = Label::create(letter, "bigFont.fnt");
                label->setScale(0.45f);
                label->setPosition(obj->getContentSize() / 2.f);
                label->setColor(getModSetting<ccColor3B, "obj-color">());
                label->setOpacity(255 * getModSetting<f64, "obj-opacity">());
                obj->addChild(label, 1);
            }
        }

        if(getModSetting<bool, "color-override">()) {
            obj->m_activeMainColorID   = -1;
            obj->m_activeDetailColorID = -1;
            obj->m_detailUsesHSV       = false;
            obj->m_baseUsesHSV         = false;
        }
        obj->m_isHide         = false;
        obj->m_isDontFade     = true;
        obj->m_isDontEnter    = true;
        obj->m_hasNoGlow      = true;
        obj->m_usesAudioScale = false;
        obj->m_hasNoParticles = true;
        obj->m_hasParticles   = false;

        PlayLayer::addObject(obj);
    }

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        if(mgr.isEnabled())
            this->toggleBGEffectVisibility(false);
    }

    void updateVisibility(f32 dt) {
        PlayLayer::updateVisibility(dt);

        if(mgr.isEnabled() && getModSetting<bool, "color-override">()) {
            static constexpr StaticTuple<
                StaticTuple<1000, string::ConstexprString{"bg-color"}>{},
                StaticTuple<1001, string::ConstexprString{"g1-color"}>{},
                StaticTuple<1002, string::ConstexprString{"line-color"}>{},
                StaticTuple<1004, string::ConstexprString{"obj-color"}>{},
                StaticTuple<1009, string::ConstexprString{"g2-color"}>{}>
                colorSettings;

            colorSettings.forEach([m_effectManager = m_effectManager](
                                      auto setting) {
                using Setting = decltype(setting);

                if(ColorAction* action = m_effectManager->getColorAction(
                       Setting::template get<0>()))
                    action->m_color =
                        getModSetting<ccColor3B, Setting::template get<1>()>();
            });
        }
    }
};

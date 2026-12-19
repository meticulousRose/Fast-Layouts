#include <Geode/modify/GameObject.hpp>
#include "../includes.hpp"

import Manager;
import Boost.Unordered;

using namespace boost::unordered;

static GameObject* getObjectByUniqueID(GJBaseGameLayer* gjbgl, int uniqueID) {
    if(!gjbgl || !gjbgl->m_objects)
        return nullptr;
    for(auto* obj : geode::cocos::CCArrayExt<GameObject*>(gjbgl->m_objects))
        if(obj && obj->m_uniqueID == uniqueID)
            return obj;
    return nullptr;
}

class $modify(GameObjectHook, GameObject) {
    struct Fields {
        bool bypassOpacity{};
        bool modLock{};
    };

    void setOpacity(unsigned char opacity) {
        if(Manager::get().isEnabled()) {
            m_opacityMod  = 1.0;
            m_opacityMod2 = 1.0;

            const auto fields = m_fields.self();
            if(!fields->bypassOpacity)
                opacity = 255 * getModSetting<float, "obj-opacity">();
            else {
                if(!fields->modLock)
                    return;
            }
        }
        GameObject::setOpacity(opacity);
    }

    bool shouldBlendColor(GJSpriteColor* color, bool mainColor) {
        if(Manager::get().isEnabled())
            return false;
        return GameObject::shouldBlendColor(color, mainColor);
    }

    void addGlow(std::string p0) {
        if(!Manager::get().isEnabled())
            return GameObject::addGlow(std::move(p0));

        static const unordered_flat_set decoIDs{
            902, 943, 944, 945, 946, 947, 948, 949, 950, 951, 980, 981, 982,
            983, 984, 985, 986, 987, 988, 1023, 1024, 1025, 1026, 1027, 1028,
            1029, 1030, 1031, 1032, 1063, 1064, 1065, 1066, 1067, 1068, 1069,
            1070, 1071
        };

        const bool isDecoration = m_isNoTouch ||
            m_objectType == GameObjectType::Decoration ||
            (m_objectID >= 506 && m_objectID <= 640) ||
            decoIDs.contains(m_objectID);

        if(m_objectID != 44 && isDecoration) {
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
            m_classType != GameObjectClassType::Smart) {
            const auto obj         = typeinfo_cast<EnhancedGameObject*>(this);
            obj->m_disableRotation = true;
            obj->m_singleFrame     = 1;
            obj->m_animationRandomizedStart = false;
        }
    }

    bool shouldKeepColor() {
        static const unordered_flat_set keepColorObjs{
            GameObjectType::InverseGravityPortal,
            GameObjectType::NormalGravityPortal,
            GameObjectType::ShipPortal,
            GameObjectType::CubePortal,
            GameObjectType::YellowJumpPad,
            GameObjectType::PinkJumpPad,
            GameObjectType::GravityPad,
            GameObjectType::YellowJumpRing,
            GameObjectType::PinkJumpRing,
            GameObjectType::GravityRing,
            GameObjectType::InverseMirrorPortal,
            GameObjectType::NormalMirrorPortal,
            GameObjectType::BallPortal,
            GameObjectType::RegularSizePortal,
            GameObjectType::MiniSizePortal,
            GameObjectType::UfoPortal,
            GameObjectType::Modifier,
            GameObjectType::DualPortal,
            GameObjectType::SoloPortal,
            GameObjectType::WavePortal,
            GameObjectType::RobotPortal,
            GameObjectType::TeleportPortal,
            GameObjectType::GreenRing,
            GameObjectType::DropRing,
            GameObjectType::SpiderPortal,
            GameObjectType::RedJumpPad,
            GameObjectType::RedJumpRing,
            GameObjectType::CustomRing,
            GameObjectType::DashRing,
            GameObjectType::GravityDashRing,
            GameObjectType::SwingPortal,
            GameObjectType::GravityTogglePortal,
            GameObjectType::SpiderOrb,
            GameObjectType::SpiderPad,
            GameObjectType::TeleportOrb
        };

        return m_objectID == 38 || m_objectID == 749 || m_objectID == 2064 ||
            keepColorObjs.contains(m_objectType);
    }

    void setObjectColor(const ccColor3B& color) {
        if(!Manager::get().isEnabled() || m_objectID == 44)
            return GameObject::setObjectColor(color);

        if(m_objectID == 38)
            if(const auto parent = as<GameObjectHook*>(
                   getObjectByUniqueID(GJBaseGameLayer::get(), m_uniqueID - 1));
                parent->m_isNoTouch) {
                m_fields->bypassOpacity = true;
                m_fields->modLock       = true;
                this->setOpacity(1);
                m_fields->modLock = false;
            }

        const auto finalColor =
            shouldKeepColor() ? color : getModSetting<ccColor3B, "obj-color">();


        GameObject::setObjectColor(finalColor);
    }

    void setChildColor(const ccColor3B& color) {
        if(Manager::get().isEnabled() && !shouldKeepColor())
            return GameObject::setChildColor(
                getModSetting<ccColor3B, "obj-color">());
        GameObject::setChildColor(color);
    }
};

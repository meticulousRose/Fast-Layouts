#include <Geode/modify/GameObject.hpp>
#include "../includes.hpp"

import Manager;
import Boost.Unordered;

class $modify(GameObject) {
    void setOpacity(unsigned char opacity) {
        if(Manager::get().isEnabled()) {
            m_opacityMod  = 1.0;
            m_opacityMod2 = 1.0;
            opacity       = 255 * 0.6;
        }
        GameObject::setOpacity(opacity);
    }

    bool shouldBlendColor(GJSpriteColor* color, bool mainColor) {
        if(Manager::get().isEnabled())
            return false;
        return GameObject::shouldBlendColor(color, mainColor);
    }

    void addGlow(std::string p0) {
        static const boost::unordered::unordered_flat_set decoIDs = {
            902, 943, 944, 945, 946, 947, 948, 949, 950, 951, 980, 981, 982,
            983, 984, 985, 986, 987, 988, 1023, 1024, 1025, 1026, 1027, 1028,
            1029, 1030, 1031, 1032, 1063, 1064, 1065, 1066, 1067, 1068, 1069,
            1070, 1071
        };

        if(!Manager::get().isEnabled())
            GameObject::addGlow(std::move(p0));

        if(Manager::get().isEnabled()) {
            if(m_objectID != 44 &&
                (m_isNoTouch || m_objectType == GameObjectType::Decoration ||
                    (m_objectID >= 506 && m_objectID <= 640) ||
                    decoIDs.contains(m_objectID)))
                m_isHide = true;
            else {
                m_isHide         = false;
                m_isDontFade     = true;
                m_isDontEnter    = true;
                m_hasNoGlow      = true;
                m_detailUsesHSV  = false;
                m_baseUsesHSV    = false;
                m_usesAudioScale = false;
                m_hasNoParticles = true;
                m_hasParticles   = false;

                if(const auto obj = typeinfo_cast<EnhancedGameObject*>(this)) {
                    obj->m_disableRotation          = true;
                    obj->m_singleFrame              = 1;
                    obj->m_animationRandomizedStart = false;
                }
            }
        }
    }
};

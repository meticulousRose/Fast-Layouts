#include <Geode/modify/GameObject.hpp>
#include "../includes.hpp"

import Manager;

static GameObject* getObjectByUniqueID(
    const GJBaseGameLayer* gjbgl, i32 uniqueID) noexcept {
    if(!gjbgl || !gjbgl->m_objects || !gjbgl->m_objects->data)
        return nullptr;

    const auto* arr = gjbgl->m_objects->data;
    const std::span objects{
        reinterpret_cast<GameObject**>(arr->arr), (arr->num)
    };

    const auto it = std::ranges::lower_bound(
        objects, uniqueID, {}, &GameObject::m_uniqueID);

    if(it != objects.end() && (*it)->m_uniqueID == uniqueID)
        return *it;

    return nullptr;
}

class $modify(FLGameObject, GameObject) {
    struct Fields {
        bool bypassOpacity{};
        bool modLock{};
    };

    void setOpacity(u8 opacity) {
        if(!Manager::get().isEnabled())
            return GameObject::setOpacity(opacity);

        m_opacityMod  = 1.0;
        m_opacityMod2 = 1.0;

        const auto fields = m_fields.self();
        if(fields->bypassOpacity && !fields->modLock)
            return;

        // clang-format off
        static constexpr std::array portalTypes{
            GameObjectType::InverseGravityPortal,
            GameObjectType::NormalGravityPortal,
            GameObjectType::ShipPortal,
            GameObjectType::CubePortal,
            GameObjectType::InverseMirrorPortal,
            GameObjectType::NormalMirrorPortal,
            GameObjectType::BallPortal,
            GameObjectType::RegularSizePortal,
            GameObjectType::MiniSizePortal,
            GameObjectType::UfoPortal,
            GameObjectType::DualPortal,
            GameObjectType::SoloPortal,
            GameObjectType::WavePortal,
            GameObjectType::RobotPortal,
            GameObjectType::TeleportPortal,
            GameObjectType::SpiderPortal,
            GameObjectType::SwingPortal,
            GameObjectType::GravityTogglePortal
        };
        // clang-format on

        static constexpr std::array portalIDs{
            38, 44, 200, 201, 202, 203, 749, 1334, 2064
        };

        if(!fields->bypassOpacity) {
            if(std::ranges::contains(portalIDs, m_objectID) ||
                std::ranges::contains(portalTypes, m_objectType))
                opacity = 255 * getModSetting<f32, "portal-opacity">();
            else
                opacity = 255 * getModSetting<f32, "obj-opacity">();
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

        auto isDecoration = [m_objectID = m_objectID, m_isNoTouch = m_isNoTouch,
                                m_objectType = m_objectType] {
            if(m_objectID == 44)
                return false;
            if(m_isNoTouch || m_objectType == GameObjectType::Decoration)
                return true;

            // clang-format off
            static constexpr std::array decoRanges{
                std::pair{506, 640},
                std::pair{902, 902},
                std::pair{943, 951},
                std::pair{980, 988},
                std::pair{1023, 1032},
                std::pair{1063, 1071}
            };
            // clang-format on

            return std::ranges::any_of(decoRanges, [m_objectID](auto range) {
                auto [min, max] = range;
                return m_objectID >= min && m_objectID <= max;
            });
        };

        if(isDecoration()) {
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

    bool shouldKeepColor() const {
        static constexpr std::array keepIDs{
            38, 44, 200, 201, 202, 203, 749, 1334, 1594, 2064
        };
        if(std::ranges::contains(keepIDs, m_objectID))
            return true;

        // clang-format off
        static constexpr std::array changeColorTypes{
            GameObjectType::Solid,
            GameObjectType::Hazard,
            GameObjectType::Modifier,
            GameObjectType::Breakable,
            GameObjectType::SecretCoin,
            GameObjectType::Slope,
            GameObjectType::Collectible,
            GameObjectType::UserCoin,
            GameObjectType::CustomRing,
            GameObjectType::CollisionObject,
            GameObjectType::Special,
            GameObjectType::EnterEffectObject,
            GameObjectType::AnimatedHazard
        };
        // clang-format on

        return !std::ranges::contains(changeColorTypes, m_objectType);
    }

    void setObjectColor(const ccColor3B& color) {
        if(!Manager::get().isEnabled())
            return GameObject::setObjectColor(color);

        if(m_objectID == 38)
            if(const auto parent = as<FLGameObject*>(
                   getObjectByUniqueID(GJBaseGameLayer::get(), m_uniqueID - 1));
                parent->m_isNoTouch) {
                m_fields->bypassOpacity = true;
                m_fields->modLock       = true;
                this->setOpacity(0);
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

        const auto finalColor =
            shouldKeepColor() ? color : getModSetting<ccColor3B, "obj-color">();

        GameObject::setChildColor(finalColor);
    }

    void customSetup() override {
        auto shouldVisible = [](i32 id) {
            static constexpr std::array IDs{
                1755, 1813, 1829, 1859, 2866, 2069, 3645, 3640, 1816, 3643
            };
            return std::ranges::contains(IDs, id);
        };

        if(!Manager::get().isEnabled() ||
            !getModSetting<bool, "special-block-visibility">())
            return GameObject::customSetup();

        const bool editorEnabled = m_editorEnabled;
        const i32 id             = m_objectID;
        m_editorEnabled          = editorEnabled || shouldVisible(id);

        GameObject::customSetup();
        m_editorEnabled = editorEnabled;
    }
};

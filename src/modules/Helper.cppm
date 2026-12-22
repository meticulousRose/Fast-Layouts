module;

#include "../includes.hpp"

export module Helper;

import Utils;

// things got a little crazy
export namespace fl::helper {
    bool isEffectObj(i32 id) { // kinda accurate name
        if((id >= 2903 && id <= 2924) || (id >= 15 && id <= 17))
            return true;
        static constexpr std::array IDs{
            32, 1520, 1612, 1818, 3010, 3029, 3030, 3031, 3608
        };

        const bool tint =
            !getModSetting<bool, "color-override">() && id == 3010;

        return std::ranges::contains(IDs, id) || tint;
    };

    bool isSpecialBlock(i32 id) {
        static constexpr std::array IDs{
            1755, 1813, 1829, 1859, 2866, 2069, 3645, 3640, 1816, 3643
        };

        return std::ranges::contains(IDs, id);
    };

    bool isPortalRelated(const GameObject* obj) {
        // clang-format off
        static constexpr std::array types{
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

        static constexpr std::array IDs{
            38, 44, 200, 201, 202, 203, 749, 1334, 2064
        };

        return std::ranges::contains(IDs, obj->m_objectID) ||
            std::ranges::contains(types, obj->m_objectType);
    }

    bool isScaledPortal(const GameObject* obj) {
        return isPortalRelated(obj) &&
            (obj->m_scaleX >= getModSetting<f64, "scaled-portal-threshold">() ||
                obj->m_scaleY >=
                    getModSetting<f64, "scaled-portal-threshold">());
    }

    bool isDecoration(const GameObject* obj) {
        if(obj->m_objectID == 44)
            return false;
        if(obj->m_isNoTouch || obj->m_objectType == GameObjectType::Decoration)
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

        return std::ranges::any_of(
            decoRanges, [id = obj->m_objectID](auto range) {
                auto [min, max] = range;
                return id >= min && id <= max;
            });
    }

    bool shouldKeepColor(const GameObject* obj) {
        static constexpr std::array IDs{
            38, 44, 200, 201, 202, 203, 749, 1334, 1594, 2064
        };

        if(std::ranges::contains(IDs, obj->m_objectID))
            return true;

        // clang-format off
        static constexpr std::array types{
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

        return !std::ranges::contains(types, obj->m_objectType);
    }

    GameObject* getObjectByUniqueID(
        const GJBaseGameLayer* gjbgl, i32 uniqueID) {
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
}

module;

#include "../includes.hpp"

export module Helper;

import Cache;
import Utils;

#define i32_entry static constexpr i32

// things got a little crazy
export namespace fl::helper {
    struct ObjIDs {
        i32_entry TallRod                    = 15;
        i32_entry MediumRod                  = 16;
        i32_entry ShortRod                   = 17;
        i32_entry EnableGhostTrail           = 32;
        i32_entry PortalBack                 = 38;
        i32_entry Checkpoint                 = 44;
        i32_entry SlowSpeed                  = 200;
        i32_entry NormalSpeed                = 201;
        i32_entry FastSpeed                  = 202;
        i32_entry FasterSpeed                = 203;
        i32_entry LinkedOrangeTeleport       = 749;
        i32_entry FastestSpeed               = 1334;
        i32_entry ShakeTrigger               = 1520;
        i32_entry ToggleOrb                  = 1594;
        i32_entry HidePlayer                 = 1612;
        i32_entry DBlock                     = 1755;
        i32_entry JBlock                     = 1813;
        i32_entry CollisionBlock             = 1816;
        i32_entry BGEffectOn                 = 1818;
        i32_entry SBlock                     = 1829;
        i32_entry HBlock                     = 1859;
        i32_entry UnlinkedOrangeTeleport     = 2064;
        i32_entry ForceBlock                 = 2069;
        i32_entry FBlock                     = 2866;
        i32_entry GradientTrigger            = 2903;
        i32_entry ShaderTrigger              = 2904;
        i32_entry ShockWaveTrigger           = 2905;
        i32_entry ShockLineTrigger           = 2907;
        i32_entry GlitchTrigger              = 2909;
        i32_entry ChromaticAberrationTrigger = 2910;
        i32_entry ChromaticGlitchTrigger     = 2911;
        i32_entry PixelateTrigger            = 2912;
        i32_entry LensCircleTrigger          = 2913;
        i32_entry RadialBlurTrigger          = 2914;
        i32_entry MotionBlurTrigger          = 2915;
        i32_entry BulgeTrigger               = 2916;
        i32_entry PinchTrigger               = 2917;
        i32_entry GrayscaleTrigger           = 2919;
        i32_entry SepiaTrigger               = 2920;
        i32_entry InvertColorTrigger         = 2921;
        i32_entry HueTrigger                 = 2922;
        i32_entry EditColorTrigger           = 2923;
        i32_entry SplitScreenTrigger         = 2924;
        i32_entry AreaTint                   = 3010;
        i32_entry ChangeBG                   = 3029;
        i32_entry ChangeG                    = 3030;
        i32_entry ChangeMG                   = 3031;
        i32_entry SpawnParticles             = 3608;
        i32_entry StateBlock                 = 3640;
        i32_entry ToggleBlock                = 3643;
        i32_entry ForceCircle                = 3645;
    };

    bool isEffectObj(i32 id) { // kinda accurate name
        if((id >= ObjIDs::GradientTrigger &&
               id <= ObjIDs::SplitScreenTrigger) ||
            (id >= ObjIDs::TallRod && id <= ObjIDs::ShortRod))
            return true;

        static constexpr std::array IDs{
            ObjIDs::EnableGhostTrail, ObjIDs::ShakeTrigger, ObjIDs::HidePlayer,
            ObjIDs::BGEffectOn, ObjIDs::AreaTint, ObjIDs::ChangeBG,
            ObjIDs::ChangeG, ObjIDs::ChangeMG, ObjIDs::SpawnParticles
        };

        const bool tint =
            !getModSetting<bool, "color-override">() && id == ObjIDs::AreaTint;


        return Lookup<IDs>::contains(id) || tint;
    };

    bool isSpecialBlock(i32 id) {
        static constexpr std::array IDs{
            ObjIDs::DBlock, ObjIDs::JBlock, ObjIDs::SBlock, ObjIDs::HBlock,
            ObjIDs::FBlock, ObjIDs::ForceBlock, ObjIDs::ForceCircle,
            ObjIDs::StateBlock, ObjIDs::CollisionBlock, ObjIDs::ToggleBlock
        };

        return Lookup<IDs>::contains(id);
    };

    bool isPortalRelated(const GameObject* obj) {
        static constexpr std::array types{
            GameObjectType::InverseGravityPortal,
            GameObjectType::NormalGravityPortal, GameObjectType::ShipPortal,
            GameObjectType::CubePortal, GameObjectType::InverseMirrorPortal,
            GameObjectType::NormalMirrorPortal, GameObjectType::BallPortal,
            GameObjectType::RegularSizePortal, GameObjectType::MiniSizePortal,
            GameObjectType::UfoPortal, GameObjectType::DualPortal,
            GameObjectType::SoloPortal, GameObjectType::WavePortal,
            GameObjectType::RobotPortal, GameObjectType::TeleportPortal,
            GameObjectType::SpiderPortal, GameObjectType::SwingPortal,
            GameObjectType::GravityTogglePortal
        };

        static constexpr std::array IDs{
            ObjIDs::PortalBack, ObjIDs::Checkpoint, ObjIDs::SlowSpeed,
            ObjIDs::NormalSpeed, ObjIDs::FastSpeed, ObjIDs::FasterSpeed,
            ObjIDs::LinkedOrangeTeleport, ObjIDs::FastestSpeed,
            ObjIDs::UnlinkedOrangeTeleport
        };

        return Lookup<IDs>::contains(obj->m_objectID) ||
            Lookup<types>::contains(obj->m_objectType);
    }

    bool isScaledPortal(const GameObject* obj) {
        return isPortalRelated(obj) &&
            (obj->m_scaleX >= getModSetting<f64, "scaled-portal-threshold">() ||
                obj->m_scaleY >=
                    getModSetting<f64, "scaled-portal-threshold">());
    }

    bool isDecoration(const GameObject* obj) {
        static constexpr std::array IDs{
            ObjIDs::Checkpoint, ObjIDs::UnlinkedOrangeTeleport
        };

        if(Lookup<IDs>::contains(obj->m_objectID))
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

        return Lookup<decoRanges>::contains(obj->m_objectID);
    }

    bool shouldKeepColor(const GameObject* obj) {
        static constexpr std::array IDs{
            ObjIDs::PortalBack, ObjIDs::Checkpoint, ObjIDs::SlowSpeed,
            ObjIDs::NormalSpeed, ObjIDs::FastSpeed, ObjIDs::FasterSpeed,
            ObjIDs::LinkedOrangeTeleport, ObjIDs::FastestSpeed,
            ObjIDs::ToggleOrb, ObjIDs::UnlinkedOrangeTeleport
        };

        if(Lookup<IDs>::contains(obj->m_objectID))
            return true;

        static constexpr std::array types{
            GameObjectType::Solid, GameObjectType::Hazard,
            GameObjectType::Modifier, GameObjectType::Breakable,
            GameObjectType::SecretCoin, GameObjectType::Slope,
            GameObjectType::Collectible, GameObjectType::UserCoin,
            GameObjectType::CustomRing, GameObjectType::CollisionObject,
            GameObjectType::Special, GameObjectType::EnterEffectObject,
            GameObjectType::AnimatedHazard
        };

        return !Lookup<types>::contains(obj->m_objectType);
    }

    Result<GameObject&> getObjectByUniqueID(i32 uniqueID) {
        GEODE_UNWRAP_INTO(const auto& gjbgl, getGJBGL());

        if(!gjbgl.m_objects || !gjbgl.m_objects->data)
            return Err("m_objects is null");

        const auto* arr = gjbgl.m_objects->data;
        const std::span objects{
            reinterpret_cast<GameObject**>(arr->arr), (arr->num)
        };

        const auto it = std::ranges::lower_bound(
            objects, uniqueID, {}, &GameObject::m_uniqueID);

        if(it != objects.end() && *it && (*it)->m_uniqueID == uniqueID)
            return Ok(**it);

        return Err("uniqueID {} not found", uniqueID);
    }
}

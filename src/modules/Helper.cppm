module;

#include "../includes.hpp"

export module Helper;

import Utils;

// things got a little crazy
export namespace fl::helper {
    enum class ObjIDs : i32 {
        TallRod                    = 15,
        MediumRod                  = 16,
        ShortRod                   = 17,
        EnableGhostTrail           = 32,
        PortalBack                 = 38,
        Checkpoint                 = 44,
        SlowSpeed                  = 200,
        NormalSpeed                = 201,
        FastSpeed                  = 202,
        FasterSpeed                = 203,
        LinkedOrangeTeleport       = 749,
        FastestSpeed               = 1334,
        ShakeTrigger               = 1520,
        ToggleOrb                  = 1594,
        HidePlayer                 = 1612,
        DBlock                     = 1755,
        JBlock                     = 1813,
        CollisionBlock             = 1816,
        BGEffectOn                 = 1818,
        SBlock                     = 1829,
        HBlock                     = 1859,
        UnlinkedOrangeTeleport     = 2064,
        ForceBlock                 = 2069,
        FBlock                     = 2866,
        GradientTrigger            = 2903,
        ShaderTrigger              = 2904,
        ShockWaveTrigger           = 2905,
        ShockLineTrigger           = 2907,
        GlitchTrigger              = 2909,
        ChromaticAberrationTrigger = 2910,
        ChromaticGlitchTrigger     = 2911,
        PixelateTrigger            = 2912,
        LensCircleTrigger          = 2913,
        RadialBlurTrigger          = 2914,
        MotionBlurTrigger          = 2915,
        BulgeTrigger               = 2916,
        PinchTrigger               = 2917,
        GrayscaleTrigger           = 2919,
        SepiaTrigger               = 2920,
        InvertColorTrigger         = 2921,
        HueTrigger                 = 2922,
        EditColorTrigger           = 2923,
        SplitScreenTrigger         = 2924,
        AreaTint                   = 3010,
        ChangeBG                   = 3029,
        ChangeG                    = 3030,
        ChangeMG                   = 3031,
        SpawnParticles             = 3608,
        StateBlock                 = 3640,
        ToggleBlock                = 3643,
        ForceCircle                = 3645
    };

    bool isEffectObj(ObjIDs id) { // kinda accurate name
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

    bool isSpecialBlock(ObjIDs id) {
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

        return Lookup<IDs>::contains(as<ObjIDs>(obj->m_objectID)) ||
            Lookup<types>::contains(obj->m_objectType);
    }

    bool isScaledPortal(const GameObject* obj) {
        return isPortalRelated(obj) &&
            (obj->m_scaleX >= getModSetting<f64, "scaled-portal-threshold">() ||
                obj->m_scaleY >=
                    getModSetting<f64, "scaled-portal-threshold">());
    }

    bool isDecoration(const GameObject* obj) {
        if(as<ObjIDs>(obj->m_objectID) == ObjIDs::Checkpoint)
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

        if(Lookup<IDs>::contains(as<ObjIDs>(obj->m_objectID)))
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

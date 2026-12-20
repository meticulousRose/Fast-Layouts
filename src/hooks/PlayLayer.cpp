#include <Geode/modify/PlayLayer.hpp>
#include "../includes.hpp"

import Manager;

class $modify(PlayLayer) {
    template <i32 ID, string::ConstexprString Key>
    struct ColorSetting {
        static constexpr i32 id   = ID;
        static constexpr auto key = Key;
    };

    void addObject(GameObject* obj) {
        if(Manager::get().isEnabled()) {
            auto shouldDelete = [](i32 id) {
                if((id >= 2903 && id <= 2924) || (id >= 15 && id <= 17))
                    return true;
                static constexpr std::array IDs{
                    32, 1520, 1612, 1818, 3010, 3029, 3030, 3608
                };
                return std::ranges::contains(IDs, id);
            };

            if(shouldDelete(obj->m_objectID))
                return; // disable some effects

            obj->m_activeMainColorID   = -1;
            obj->m_activeDetailColorID = -1;
            obj->m_isHide              = false;
            obj->m_isDontFade          = true;
            obj->m_isDontEnter         = true;
            obj->m_hasNoGlow           = true;
            obj->m_detailUsesHSV       = false;
            obj->m_baseUsesHSV         = false;
            obj->m_usesAudioScale      = false;
            obj->m_hasNoParticles      = true;
            obj->m_hasParticles        = false;
        }

        PlayLayer::addObject(obj);
    }

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        if(Manager::get().isEnabled())
            this->toggleBGEffectVisibility(false);
    }

    void updateVisibility(f32 dt) {
        PlayLayer::updateVisibility(dt);

        if(Manager::get().isEnabled()) {
            // clang-format off
            static constexpr std::tuple<
                ColorSetting<1000, "bg-color">,
                ColorSetting<1001, "g1-color">,
                ColorSetting<1002, "line-color">,
                ColorSetting<1004, "obj-color">,
                ColorSetting<1009, "g2-color">>
                colorPairs;
            // clang-format on
            std::apply(
                [m_effectManager = m_effectManager]<typename... Pairs>(const Pairs&...) {
                    auto applyColor = [m_effectManager]<typename Pair>() {
                        if(ColorAction* action =
                                m_effectManager->getColorAction(Pair::id))
                            action->m_color =
                                getModSetting<ccColor3B, Pair::key>();
                    };

                    (applyColor.template operator()<Pairs>(), ...);
                },
                colorPairs);
        }
    }
};

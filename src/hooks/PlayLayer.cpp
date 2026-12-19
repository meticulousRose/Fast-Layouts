#include <Geode/modify/PlayLayer.hpp>
#include "../includes.hpp"

import Manager;
import Boost.Unordered;

using namespace boost::unordered;

class $modify(PlayLayer) {
    template <int ID, string::ConstexprString Key>
    struct ColorSetting {
        static constexpr int id   = ID;
        static constexpr auto key = Key;
    };

    void addObject(GameObject* obj) {
        if(Manager::get().isEnabled()) {
            if(const auto id = obj->m_objectID; (id >= 2903 && id <= 2924) ||
                (id >= 15 && id <= 17) || id == 1612 || id == 32 ||
                id == 1818 || id == 3608 || id == 1520 || id == 3010)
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

    void updateVisibility(float dt) {
        PlayLayer::updateVisibility(dt);

        if(Manager::get().isEnabled()) {
            static constexpr std::tuple<
                ColorSetting<1000, "bg-color">,
                ColorSetting<1001, "g1-color">,
                ColorSetting<1002, "line-color">,
                ColorSetting<1004, "obj-color">,
                ColorSetting<1009, "g2-color">>
                colorPairs;

            std::apply(
                [&]<typename... Pairs>(const Pairs&...) {
                    auto applyColor = [&]<typename Pair>() {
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

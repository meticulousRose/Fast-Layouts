module;

#include <Geode/modify/GJGameLevel.hpp>
#include "includes.hpp"

export module FLGameLevel;

export { // goofy modify macro
    class $modify(FLGameLevel, GJGameLevel) {
        struct Fields {
            bool m_layoutMode;
        };
    };
}
#pragma once
#include <Geode/loader/EventExport.hpp>
#define MY_MOD_ID "metrose.fast-layouts"

namespace fl {
    GEODE_EVENT_EXPORT(void, setAntiCheat, (bool state), (state));
    GEODE_EVENT_EXPORT(bool, getAntiCheat, (), ());
}

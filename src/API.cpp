#define GEODE_DEFINE_EVENT_EXPORTS
#include "API.hpp"

import Manager;

namespace fl { // good enough
    void setAntiCheat(bool state) { Manager::get().setAntiCheat(state); }
    bool getAntiCheat() { return Manager::get().getAntiCheat(); }
}

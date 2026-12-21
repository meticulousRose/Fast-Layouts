#define GEODE_DEFINE_EVENT_EXPORTS
#include "API.hpp"

import Manager;
static auto& mgr = Manager::get();

// clang-format off
namespace fl::cheats { // good enough
    void registerMod(const geode::Mod* mod) {
        mgr.addModToAC(mod);
    }

    void unregisterMod(const geode::Mod* mod) {
        mgr.removeModToAC(mod);
    }

    [[nodiscard]] bool isModRegistered(const geode::Mod* mod) {
        return mgr.isModInAC(mod);
    }
}
// clang-format on

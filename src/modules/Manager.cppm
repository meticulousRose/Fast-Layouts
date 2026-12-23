module;

#include "../includes.hpp"

export module Manager;

export import Utils; // im lazy
export import Helper;
export import Cache;

export class Manager {
    bool state{};
    bool cachedEnabled{};
    std::vector<const Mod*> antiCheat{};

public:
    static auto& get() {
        static auto i = Manager();
        return i;
    }

    // le api
    bool isACActive() const { return !antiCheat.empty(); }
    bool isModInAC(const Mod* mod) const {
        return std::ranges::contains(antiCheat, mod);
    }
    void addModToAC(const Mod* mod) {
        if(!isModInAC(mod))
            antiCheat.push_back(mod);
    }
    void removeModToAC(const Mod* mod) {
        if(const auto it = std::ranges::find(antiCheat, mod);
            it != antiCheat.end()) {
            *it = antiCheat.back();
            antiCheat.pop_back();
        }
    }

    void setState(const bool in) { state = in; }

    bool isEnabled() const noexcept { return cachedEnabled; }
    void updateCache() { // level editor no no
        const auto squidward = getGJBGL();

        cachedEnabled = state && squidward.isOk() &&
            !squidward.unwrap().m_isEditor && antiCheat.empty();
    }
};

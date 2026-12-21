module;

#include "includes.hpp"

export module Manager;

export import Utils; // im lazy
export import Helper;

export class Manager {
    bool state{};
    std::vector<const Mod*> antiCheat{};

    GameObject* trigger{};
    i32 sectionIndex{};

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

    // thingys for special blocks
    void setTriggerVars(GameObject* in) {
        if(in) {
            trigger      = in;
            sectionIndex = in->m_outerSectionIndex;
        } else
            trigger = nullptr;
    }
    GameObject* getTrigger() const { return trigger; }
    bool getSectionIndex() const { return sectionIndex; }

    void setState(const bool in) { state = in; }
    bool isEnabled() const { // level editor no no
        const auto whoLivesInAPineappleUnderTheSea = GJBaseGameLayer::get();
        return state && whoLivesInAPineappleUnderTheSea &&
            !whoLivesInAPineappleUnderTheSea->m_isEditor && !isACActive();
    }
};

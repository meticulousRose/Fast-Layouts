module;

#include "includes.hpp"

export module Manager;

export import Utils; // im lazy
export import Helper;

export class Manager {
    bool state{};
    bool antiCheat{};

    GameObject* trigger{};
    i32 sectionIndex{};

public:
    static auto& get() {
        static auto i = Manager();
        return i;
    }

    // le api
    void setAntiCheat(const bool in) { antiCheat = in; }
    bool getAntiCheat() const { return antiCheat; }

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
            !whoLivesInAPineappleUnderTheSea->m_isEditor && !antiCheat;
    }
};

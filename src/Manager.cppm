module;

#include "includes.hpp"

export module Manager;

export import Styling; // im lazy

export class Manager {
    bool state{};
    bool antiCheat{};

public:
    static auto& get() {
        static auto i = Manager();
        return i;
    }

    // le api
    void setAntiCheat(const bool in) { antiCheat = in; }
    bool getAntiCheat() const { return antiCheat; }

    void setState(const bool in) { state = in; }
    bool isEnabled() const { // level editor no no
        const auto whoLivesInAPineappleUnderTheSea = GJBaseGameLayer::get();
        return state && whoLivesInAPineappleUnderTheSea &&
            !whoLivesInAPineappleUnderTheSea->m_isEditor && !antiCheat;
    }
};

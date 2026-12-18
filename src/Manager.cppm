module;

#include "includes.hpp"

export module Manager;

export class Manager {
    bool state{};

public:
    static auto& get() {
        static auto i = Manager();
        return i;
    }

    void setState(const bool in) { state = in; }
    bool isEnabled() const { // level editor no no
        const auto gjbgl = GJBaseGameLayer::get();
        return state && gjbgl && !gjbgl->m_isEditor;
    }
};

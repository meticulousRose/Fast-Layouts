module;

#include <Geode/modify/GJBaseGameLayer.hpp>
#include "../includes.hpp"

export module Cache;

export Result<GJBaseGameLayer&> getGJBGL();

static GJBaseGameLayer* ptrGJBGL{};
class $modify(CachedGJBGL, GJBaseGameLayer) {
    struct Fields {
        ~Fields() { ptrGJBGL = nullptr; }
    };

    bool init() {
        if(!GJBaseGameLayer::init())
            return false;

        m_fields.self();
        ptrGJBGL = this;
        return true;
    }
};

module :private;

Result<GJBaseGameLayer&> getGJBGL() {
    if(ptrGJBGL)
        return Ok(*ptrGJBGL);
    return Err("GJBaseGameLayer is nullptr");
}

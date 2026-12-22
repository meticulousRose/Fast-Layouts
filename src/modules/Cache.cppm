module;

#include <Geode/modify/GJBaseGameLayer.hpp>
#include "../includes.hpp"

export module Cache;

export Result<GJBaseGameLayer&> getGJBGL();

static GJBaseGameLayer* ptrGJBGL{};
class $modify(Cache, GJBaseGameLayer) {
    bool init() {
        if(!GJBaseGameLayer::init())
            return false;
        ptrGJBGL = this;
        return true;
    }

    void destructor() {
        if(ptrGJBGL == this)
            ptrGJBGL = nullptr;
        GJBaseGameLayer::~GJBaseGameLayer();
    }
};

module :private;

Result<GJBaseGameLayer&> getGJBGL() {
    if(ptrGJBGL)
        return Ok(*ptrGJBGL);
    return Err("GJBaseGameLayer is nullptr");
}

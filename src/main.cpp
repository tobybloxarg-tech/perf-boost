#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>

using namespace geode::prelude;

// The draw override is virtual, so it uses the platform's live vtable dispatch rather than
// relying on an Android address for a non-virtual Geometry Dash method. This intentionally
// skips rendering only; particle simulation continues normally.
class $modify(PerfParticles, CCParticleSystemQuad) {
    void draw() {
        if (Mod::get()->getSettingValue<bool>("disable-particles")) return;
        CCParticleSystemQuad::draw();
    }
};

#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/GJEffectManager.hpp>

using namespace geode::prelude;

// Read settings dynamically so changes take effect without a module reload.
static bool opt(char const* id) {
    auto mod = Mod::get();
    return mod->getSettingValue<bool>("ultra-mode") || mod->getSettingValue<bool>(id);
}

// Suppress particle rendering, not simulation. This affects existing and newly-created
// particle systems immediately, without freezing their state or interfering with gameplay.
class $modify(PerfParticles, CCParticleSystemQuad) {
    void draw() {
        if (opt("no-particles")) return;
        CCParticleSystemQuad::draw();
    }
};

class $modify(PerfMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        // The director's stats display is applied when the menu is initialized.
        CCDirector::get()->setDisplayStats(Mod::get()->getSettingValue<bool>("show-fps"));
        return true;
    }
};

// Glow creation occurs while level objects are initialized; existing glow sprites are not
// removed if this preference is changed mid-level. Re-enter the level to apply it.
class $modify(PerfObject, GameObject) {
    void addGlow(std::string frame) {
        if (opt("no-glow")) return;
        GameObject::addGlow(frame);
    }
};

class $modify(PerfLayer, GJBaseGameLayer) {
    void shakeCamera(float duration, float strength, float interval) {
        if (opt("no-shake")) return;
        GJBaseGameLayer::shakeCamera(duration, strength, interval);
    }
};

class $modify(PerfEffects, GJEffectManager) {
    void updatePulseEffects(float dt) {
        if (opt("no-pulse")) return;
        GJEffectManager::updatePulseEffects(dt);
    }
};

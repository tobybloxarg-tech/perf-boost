#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystem.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/GJEffectManager.hpp>

using namespace geode::prelude;

// Ultra mode forces every optimization on.
static bool opt(char const* id) {
    auto mod = Mod::get();
    return mod->getSettingValue<bool>("ultra-mode") || mod->getSettingValue<bool>(id);
}

// Particles: only skipped when "no-particles" (or ultra mode) is on.
class $modify(PerfParticles, CCParticleSystem) {
    void update(float dt) {
        if (opt("no-particles")) return;
        CCParticleSystem::update(dt);
    }
};

class $modify(PerfMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        CCDirector::get()->setDisplayStats(Mod::get()->getSettingValue<bool>("show-fps"));
        return true;
    }
};

// Decorations are loaded normally (so the level never crashes), they are only kept invisible.
// Particle objects are NOT touched here: they only depend on the particles setting.
class $modify(PerfObject, GameObject) {
    void setVisible(bool visible) {
        if (visible && opt("hide-decorations") &&
            m_objectType == GameObjectType::Decoration &&
            !typeinfo_cast<ParticleGameObject*>(this)) {
            visible = false;
        }
        GameObject::setVisible(visible);
    }

    void addGlow(std::string frame) {
        if (opt("no-glow")) return;
        GameObject::addGlow(frame);
    }
};

// Screen shake
class $modify(PerfLayer, GJBaseGameLayer) {
    void shakeCamera(float duration, float strength, float interval) {
        if (opt("no-shake")) return;
        GJBaseGameLayer::shakeCamera(duration, strength, interval);
    }
};

// Heavy pulse trigger effects
class $modify(PerfEffects, GJEffectManager) {
    void updatePulseEffects(float dt) {
        if (opt("no-pulse")) return;
        GJEffectManager::updatePulseEffects(dt);
    }
};

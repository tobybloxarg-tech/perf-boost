#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystem.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/GameObject.hpp>

using namespace geode::prelude;

class $modify(PerfParticles, CCParticleSystem) {
    void update(float dt) {
        if (Mod::get()->getSettingValue<bool>("no-particles")) return;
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
class $modify(PerfObject, GameObject) {
    void setVisible(bool visible) {
        if (visible && m_objectType == GameObjectType::Decoration &&
            Mod::get()->getSettingValue<bool>("hide-decorations")) {
            visible = false;
        }
        GameObject::setVisible(visible);
    }
};

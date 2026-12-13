#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystem.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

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

class $modify(PerfPlay, PlayLayer) {
    void addObject(GameObject* obj) {
        if (Mod::get()->getSettingValue<bool>("hide-decorations") &&
            obj && obj->m_objectType == GameObjectType::Decoration) {
            return;
        }
        PlayLayer::addObject(obj);
    }
};

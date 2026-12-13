#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

// Skip only the virtual particle render call; simulation continues as usual.
class $modify(PerfParticles, CCParticleSystemQuad) {
    void draw() {
        if (Mod::get()->getSettingValue<bool>("disable-particles")) return;
        CCParticleSystemQuad::draw();
    }
};

// GameObject flags are set by GD's object definition; draw-time filtering does
// not remove objects or change visibility, triggers, collisions, or editor state.
class $modify(PerfDecoration, GameObject) {
    void draw() {
        if (PlayLayer::get() &&
            Mod::get()->getSettingValue<bool>("hide-decorations") &&
            (m_isDecoration || m_isDecoration2)) return;
        GameObject::draw();
    }
};

class PerfFPSOverlay : public cocos2d::CCNode {
protected:
    cocos2d::CCLabelBMFont* m_label = nullptr;
    float m_elapsed = 0.f;
    unsigned int m_frames = 0;

public:
    static PerfFPSOverlay* create() {
        auto ret = new PerfFPSOverlay();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init() {
        if (!CCNode::init()) return false;
        m_label = cocos2d::CCLabelBMFont::create("FPS: --", "bigFont.fnt");
        if (!m_label) return false;
        m_label->setScale(0.5f);
        m_label->setZOrder(10000);
        this->addChild(m_label);
        this->scheduleUpdate();
        return true;
    }

    void update(float dt) override {
        const bool enabled = Mod::get()->getSettingValue<bool>("show-fps");
        m_label->setVisible(enabled);
        if (!enabled) return;

        m_elapsed += dt;
        ++m_frames;
        if (m_elapsed >= 0.25f) {
            auto fps = static_cast<unsigned int>(m_frames / m_elapsed + 0.5f);
            m_label->setString(fmt::format("FPS: {}", fps).c_str());
            m_elapsed = 0.f;
            m_frames = 0;
        }

        auto size = cocos2d::CCDirector::sharedDirector()->getWinSize();
        auto position = Mod::get()->getSettingValue<std::string>("fps-position");
        const bool right = position == "top-right" || position == "bottom-right";
        const bool bottom = position == "bottom-left" || position == "bottom-right";
        m_label->setAnchorPoint({right ? 1.f : 0.f, bottom ? 0.f : 1.f});
        m_label->setPosition({right ? size.width - 18.f : 18.f,
                              bottom ? 18.f : size.height - 18.f});
    }
};

class $modify(PerfPlayLayer, PlayLayer) {
    void onEnter() {
        PlayLayer::onEnter();
        auto overlay = PerfFPSOverlay::create();
        if (overlay) this->addChild(overlay, 10000);
    }
};

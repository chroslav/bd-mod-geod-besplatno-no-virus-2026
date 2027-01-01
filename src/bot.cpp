#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

struct Click { int tick; bool down; int button; bool p1; };
enum class Bot { Off, Record, Play };

static Bot mode = Bot::Off;
static std::vector<Click> macro;
static size_t nextClick = 0;
static bool injecting = false;

class $modify(GJBaseGameLayer) {
    void handleButton(bool down, int button, bool p1) {
        if (PlayLayer::get()) {
            if (mode == Bot::Play && !injecting) return;
            if (mode == Bot::Record)
                macro.push_back({(int)m_gameState.m_currentProgress, down, button, p1});
        }
        GJBaseGameLayer::handleButton(down, button, p1);
    }

    void processCommands(float dt, bool isHalfTick, bool isLastTick) {
        if (mode == Bot::Play && PlayLayer::get()) {
            while (nextClick < macro.size() &&
                   macro[nextClick].tick <= (int)m_gameState.m_currentProgress) {
                auto c = macro[nextClick++];
                injecting = true;
                this->handleButton(c.down, c.button, c.p1);
                injecting = false;
            }
        }
        GJBaseGameLayer::processCommands(dt, isHalfTick, isLastTick);
    }
};

class $modify(PlayLayer) {
    void resetLevel() {
        nextClick = 0;
        if (mode == Bot::Record) macro.clear();
        PlayLayer::resetLevel();
    }
    void levelComplete() {
        if (mode == Bot::Play) m_isTestMode = true;
        PlayLayer::levelComplete();
    }
    void onQuit() {
        mode = Bot::Off;
        PlayLayer::onQuit();
    }
};

class $modify(BotPause, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        auto menu = this->getChildByID("left-button-menu");
        if (!menu) return;
        auto rec = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Rec"), this, menu_selector(BotPause::onRec));
        auto play = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Play"), this, menu_selector(BotPause::onPlay));
        menu->addChild(rec);
        menu->addChild(play);
        menu->updateLayout();
    }
    void onRec(CCObject*) {
        mode = Bot::Record;
        FLAlertLayer::create("Bot", "Recording. Restart the level.", "OK")->show();
    }
    void onPlay(CCObject*) {
        mode = Bot::Play;
        FLAlertLayer::create("Bot", "Playback. Restart the level.", "OK")->show();
    }
};

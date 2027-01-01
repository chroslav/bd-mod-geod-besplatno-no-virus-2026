#include <Geode/Geode.hpp>
#include <Geode/modify/CCHttpClient.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

static bool useBD() {
    return Mod::get()->getSavedValue<bool>("use-bd", true);
}

class BDPopup : public geode::Popup {
    bool init() {
        if (!Popup::init(260.f, 200.f)) return false;
        this->setTitle("Burmaldesh");
        addButton(useBD() ? "Server: BD" : "Server: GD", 125.f, menu_selector(BDPopup::onSwitch));
        addButton("Settings", 85.f, menu_selector(BDPopup::onSettings));
        addButton("Restart game", 45.f, menu_selector(BDPopup::onRestart));
        return true;
    }

    void addButton(char const* text, float y, SEL_MenuHandler handler) {
        auto button = CCMenuItemSpriteExtra::create(ButtonSprite::create(text), this, handler);
        m_buttonMenu->addChildAtPosition(button, Anchor::Bottom, {0.f, y});
    }

    void onSwitch(CCObject*) {
        Mod::get()->setSavedValue("use-bd", !useBD());
        FLAlertLayer::create("Burmaldesh", "Server changed. Press Restart game.", "OK")->show();
    }
    void onSettings(CCObject*) { openSettingsPopup(Mod::get()); }
    void onRestart(CCObject*) { utils::game::restart(true); }

public:
    static BDPopup* create() {
        auto ret = new BDPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(cocos2d::extension::CCHttpClient) {
    void send(cocos2d::extension::CCHttpRequest* request) {
        if (useBD()) {
            std::string url = request->getUrl();
            auto server = Mod::get()->getSettingValue<std::string>("server-url");
            for (std::string from : {
                "https://www.boomlings.com/database",
                "http://www.boomlings.com/database",
                "https://boomlings.com/database",
                "http://boomlings.com/database"
            }) {
                if (url.starts_with(from)) {
                    url.replace(0, from.size(), server);
                    request->setUrl(url.c_str());
                    break;
                }
            }
        }
        CCHttpClient::send(request);
    }
};

class $modify(BDMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        if (auto menu = this->getChildByID("bottom-menu")) {
            auto button = CCMenuItemSpriteExtra::create(
                ButtonSprite::create("BD"), this, menu_selector(BDMenu::onBD));
            button->setID("bd-button"_spr);
            menu->addChild(button);
            menu->updateLayout();
        }
        return true;
    }
    void onBD(CCObject*) { BDPopup::create()->show(); }
};

class $modify(BDPause, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        if (auto menu = this->getChildByID("right-button-menu")) {
            auto button = CCMenuItemSpriteExtra::create(
                ButtonSprite::create("BD"), this, menu_selector(BDPause::onBD));
            button->setID("bd-button"_spr);
            menu->addChild(button);
            menu->updateLayout();
        }
    }
    void onBD(CCObject*) { BDPopup::create()->show(); }
};

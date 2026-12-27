#include <Geode/Geode.hpp>
#include <Geode/modify/CCHttpClient.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

static bool useBD() {
    return Mod::get()->getSavedValue<bool>("use-bd", true);
}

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
                ButtonSprite::create(useBD() ? "BD" : "GD"),
                this, menu_selector(BDMenu::onSwitch)
            );
            button->setID("switch-button"_spr);
            menu->addChild(button);
            menu->updateLayout();
        }
        return true;
    }

    void onSwitch(CCObject*) {
        Mod::get()->setSavedValue("use-bd", !useBD());
        FLAlertLayer::create(
            "Burmaldesh",
            useBD() ? "Selected: BD. Restart the game." : "Selected: GD. Restart the game.",
            "OK"
        )->show();
    }
};

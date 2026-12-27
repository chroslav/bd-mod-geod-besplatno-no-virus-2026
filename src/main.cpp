#include <Geode/Geode.hpp>
#include <Geode/modify/CCHttpClient.hpp>

using namespace geode::prelude;

class $modify(cocos2d::extension::CCHttpClient) {
    void send(cocos2d::extension::CCHttpRequest* request) {
        std::string url = request->getUrl();
        auto server = Mod::get()->getSettingValue<std::string>("server-url");

        // меняем только адреса официального сервера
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
        CCHttpClient::send(request);
    }
};

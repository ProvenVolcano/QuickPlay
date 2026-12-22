#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/FLAlertLayer.hpp>

using namespace geode::prelude;

class $modify(MyFLAlertLayer, FLAlertLayer) {
    struct Fields {
        bool platformerPopup = false;
    };

    bool init(FLAlertLayerProtocol* delegate, char const* title, std::string desc, char const* btn1, char const* btn2,
        float width, bool scroll, float height, float textScale);

    virtual void show();
};

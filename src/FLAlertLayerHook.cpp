#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"
#include "FLAlertLayerHook.hpp"

using namespace geode::prelude;

bool MyFLAlertLayer::init(FLAlertLayerProtocol* delegate, char const* title, std::string desc, char const* btn1, char const* btn2,
    float width, bool scroll, float height, float textScale) {

    if (!FLAlertLayer::init(delegate, title, desc, btn1, btn2, width, scroll, height, textScale)) {
        return false;
    }

    if (strcmp(title, "Load Save") == 0) {
        m_fields->platformerPopup = true;
    }

    return true;
}

void MyFLAlertLayer::show() {
    FLAlertLayer::show();
    if (Mod::get()->getSettingValue<bool>("platformer-popup-setting") && m_fields->platformerPopup && getClickedMyButton()) {
        setVisible(false);

        auto lvlInfoLayer = static_cast<MyLevelInfoLayer*>(cast::typeinfo_cast<LevelInfoLayer*>(getParent()->getChildByID("LevelInfoLayer")));
        if (lvlInfoLayer) {
            lvlInfoLayer->skipLoadSavePopup();
        }
    }
}

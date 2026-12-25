#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"
#include "FLAlertLayerHook.hpp"

using namespace geode::prelude;

void MyFLAlertLayer::show() {
    FLAlertLayer::show();
    if (Mod::get()->getSettingValue<bool>("platformer-popup-setting") && getTag() == 14 && getClickedMyButton()) {
        setVisible(false);

        auto lvlInfoLayer = static_cast<MyLevelInfoLayer*>(cast::typeinfo_cast<LevelInfoLayer*>(getParent()->getChildByID("LevelInfoLayer")));
        if (lvlInfoLayer) {
            lvlInfoLayer->skipLoadSavePopup();
        }
    }
}

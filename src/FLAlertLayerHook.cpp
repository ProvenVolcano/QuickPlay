#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"
#include "FLAlertLayerHook.hpp"

using namespace geode::prelude;

void MyFLAlertLayer::show() {
    FLAlertLayer::show();
    if (getTag() == 14 && Mod::get()->getSettingValue<bool>("platformer-popup-setting")) {
        log::debug("First IF");
        if (auto infoLayer = getParent()->getChildByID("LevelInfoLayer")) {
            log::debug("Second IF");
            if (auto infoLayerCast = static_cast<MyLevelInfoLayer*>(cast::typeinfo_cast<LevelInfoLayer*>(infoLayer))) {
                log::debug("Third IF");
                if (!infoLayerCast->m_fields->clickedMyButton) return;
                log::debug("Final pass");
                setVisible(false);
                infoLayerCast->skipLoadSavePopup();
            }
        }
    }
}

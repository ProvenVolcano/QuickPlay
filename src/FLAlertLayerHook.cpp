#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"
#include "FLAlertLayerHook.hpp"

using namespace geode::prelude;

void MyFLAlertLayer::show() {
    FLAlertLayer::show();
    if (getTag() == 14 && Mod::get()->getSettingValue<bool>("platformer-popup-setting")) {

        if (auto infoLayer = getParent()->getChildByID("LevelInfoLayer")) {

            if (auto infoLayerCast = static_cast<MyLevelInfoLayer*>(cast::typeinfo_cast<LevelInfoLayer*>(infoLayer))) {
                if (!infoLayerCast->m_fields->clickedMyButton) return;

                setVisible(false);
                infoLayerCast->skipLoadSavePopup();
            }
        }
    }
}

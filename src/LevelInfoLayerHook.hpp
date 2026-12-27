#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

#include "LevelCellHook.hpp"

using namespace geode::prelude;

class $modify(MyLevelInfoLayer, LevelInfoLayer) {

    struct Fields {
        bool m_allSoundsDownloaded = false;
        bool clickedMyButton = false;
        bool levelDownloaded = false;
        bool openedComments = false;
    };

    bool init(GJGameLevel* level, bool challenge);

    void tryToStartLevel();

    void levelDownloadFinished(GJGameLevel *level) override;

    void tempOnPlay();

    void openComments();

    void closeComments();

    void levelDownloadFailed(int response) override;

    void tryOpenComments();

    void onEnterTransitionDidFinish() override;

    void skipLoadSavePopup();
};

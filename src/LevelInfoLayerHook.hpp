#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

#include "LevelCellHook.hpp"

using namespace geode::prelude;

class $modify(MyLevelInfoLayer, LevelInfoLayer) {

    struct Fields {
        bool m_allSoundsDownloaded = false;
        bool levelStarted = false;

        ~Fields() {
            log::debug("LevelInfoLayer DESTRUCT");
            getClickedMyButton() = false;
            getLevelDownloaded() = false;
            getOpenedComments() = false;
        }
    };

    bool shouldDownloadLevel();

    void tryToStartLevel();

    void levelDownloadFinished(GJGameLevel *level) override;

    void onPlay(CCObject* sender);

    void tempOnPlay();

    void openComments();

    void closeComments();

    void levelDownloadFailed(int response) override;

    void tryOpenComments();

    void onEnterTransitionDidFinish() override;
};

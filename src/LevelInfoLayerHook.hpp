#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

#include "LevelCellHook.hpp"

using namespace geode::prelude;

class $modify(MyLevelInfoLayer, LevelInfoLayer) {

    struct Fields {
        bool m_allSoundsDownloaded = false;

        ~Fields() {
            log::debug("LevelInfoLayer DESTRUCT");
            clickedMyButton() = false;
            onEnterTransPlayed() = false;
            levelDownloaded() = false;
            levelStarted() = false;
            openedComments() = false;
        }
    };

    bool shouldDownloadLevel();

    void onEnterTransitionDidFinish() override;

    void tryToStartLevel(bool fromOnEnterTransition);

    // Spusti se po nacteni levelu ktery byl smazan (get it tlacitko je visible)
    void levelDownloadFinished(GJGameLevel *level) override;

    void onPlay(CCObject* sender);

    void tempOnPlay();

    void openComments();

    void closeComments();

    void levelDownloadFailed(int response) override;
};

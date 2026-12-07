#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(MyLevelInfoLayer, LevelInfoLayer) {

    struct Fields {
        bool m_allSoundsDownloaded = false;
        bool levelStarted = false;
    };

    bool init(GJGameLevel* level, bool challenge);

    bool shouldDownloadLevel();

    void onEnterTransitionDidFinish() override;

    void tryToStartLevel(bool fromOnEnterTransition);

    // Spusti se po nacteni levelu ktery byl smazan (get it tlacitko je visible)
    void levelDownloadFinished(GJGameLevel *level) override;

    void onPlay(CCObject* sender);

    void tempOnPlay();
};

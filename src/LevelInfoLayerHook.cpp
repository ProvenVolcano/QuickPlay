#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"

#include "CustomSongWidgetHook.hpp"
#include "LevelCellHook.hpp"

using namespace geode::prelude;

bool MyLevelInfoLayer::init(GJGameLevel* level, bool challenge) {
    log::debug("LevelInfoLayer init");
    if (!LevelInfoLayer::init(level, challenge)) {
        return false;
    }

    return true;

}

bool MyLevelInfoLayer::shouldDownloadLevel() {
    if (!LevelInfoLayer::shouldDownloadLevel()) {
        log::debug("ShouldDownloadLevel hook false");
        levelDownloaded = true;
        static_cast<MyCustomSongWidget*>(m_songWidget)->tryStartDownload();
        return false;
    }
    log::debug("ShouldDownloadLevel hook true");
    return true;
}

void MyLevelInfoLayer::onEnterTransitionDidFinish() {
    LevelInfoLayer::onEnterTransitionDidFinish();
    log::debug("on enter transition did finish");
    tryToStartLevel(true);
}

void MyLevelInfoLayer::tryToStartLevel(bool fromOnEnterTransition) {
    log::debug("tryToStartLevel, allSW: {}, lvlD: {}, clickMB: {}, onEnterTransP: {}, fromEnterTrans: {}",
           m_fields->m_allSoundsDownloaded, levelDownloaded, clickedMyButton, onEnterTransPlayed, fromOnEnterTransition);

    if (m_fields->m_allSoundsDownloaded && levelDownloaded && clickedMyButton && !(onEnterTransPlayed && fromOnEnterTransition)) {
        if (fromOnEnterTransition) {
            onEnterTransPlayed = true;
        }

        this->runAction(CCSequence::create(
            CCDelayTime::create(0.f),
            CCCallFunc::create(this, callfunc_selector(MyLevelInfoLayer::tempOnPlay)),
            nullptr
        ));
    }

    if (fromOnEnterTransition) {
        onEnterTransPlayed = true;
    }
}

// Spusti se po nacteni levelu ktery byl smazan (get it tlacitko je visible)
void MyLevelInfoLayer::levelDownloadFinished(GJGameLevel *level) {
    LevelInfoLayer::levelDownloadFinished(level);
    log::debug("levelDFinished hook");
    levelDownloaded = true;
    static_cast<MyCustomSongWidget*>(m_songWidget)->tryStartDownload();
    tryToStartLevel(false);
}

void MyLevelInfoLayer::tempOnPlay() {
    if (!levelStarted) {
        levelStarted = true;
        onPlay(nullptr);
    }
}

void MyLevelInfoLayer::onPlay(CCObject* sender) {
    log::debug("onPLay hook");
    LevelInfoLayer::onPlay(sender);
}

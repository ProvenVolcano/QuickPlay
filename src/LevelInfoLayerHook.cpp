#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"
#include "LevelCellHook.hpp"

using namespace geode::prelude;

bool MyLevelInfoLayer::init(GJGameLevel* level, bool challenge) {
    log::debug("LevelInfoLayer init");
    log::debug("Vlakno ID: {}", std::this_thread::get_id());
    if (!LevelInfoLayer::init(level, challenge)) {
        return false;
    }

    return true;

}

bool MyLevelInfoLayer::shouldDownloadLevel() {
    log::debug("Vlakno ID (shouldDownloadLevel): {}", std::this_thread::get_id());
    if (!LevelInfoLayer::shouldDownloadLevel()) {
        log::debug("ShouldDownloadLevel hook false");
        levelDownloaded = true;
        return false;
    }
    log::debug("ShouldDownloadLevel hook true");
    return true;
}

void MyLevelInfoLayer::onEnterTransitionDidFinish() {
    LevelInfoLayer::onEnterTransitionDidFinish();
    log::debug("on enter transition did finish");
    log::debug("Vlakno ID: {}", std::this_thread::get_id());
    tryToStartLevel(true);
}

void MyLevelInfoLayer::tryToStartLevel(bool fromOnEnterTransition) {
    log::debug("tryToStartLevel, allSW: {}, lvlD: {}, clickMB: {}, onEnterTransP: {}, fromEnterTrans: {}",
        m_fields->m_allSoundsDownloaded, levelDownloaded, clickedMyButton, onEnterTransPlayed, fromOnEnterTransition);

    if (m_fields->m_allSoundsDownloaded && levelDownloaded && clickedMyButton && !(onEnterTransPlayed && fromOnEnterTransition)) {
        if (fromOnEnterTransition) {
            onEnterTransPlayed = true;
        }

        log::debug("tryToStartLevel IF PASSED");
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
    log::debug("Vlakno ID: {}", std::this_thread::get_id());
    levelDownloaded = true;
    tryToStartLevel(false);
}

void MyLevelInfoLayer::tempOnPlay() {
    onPlay(nullptr);
}

void MyLevelInfoLayer::onPlay(CCObject* sender) {
    log::debug("onPLay hook");
    log::debug("Vlakno ID: {}", std::this_thread::get_id());
    LevelInfoLayer::onPlay(sender);
}

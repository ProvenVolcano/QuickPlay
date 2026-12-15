#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"

#include "CustomSongWidgetHook.hpp"
#include "LevelCellHook.hpp"

using namespace geode::prelude;

bool MyLevelInfoLayer::shouldDownloadLevel() {
    m_fields.self();

    if (!LevelInfoLayer::shouldDownloadLevel()) {
        levelDownloaded() = true;
        static_cast<MyCustomSongWidget*>(m_songWidget)->tryStartDownload();
        return false;
    }
    return true;
}

void MyLevelInfoLayer::onEnterTransitionDidFinish() {
    LevelInfoLayer::onEnterTransitionDidFinish();
    log::debug("on enter transition did finish");
    if (!Mod::get()->getSettingValue<bool>("song-download-setting")) {
        m_fields->m_allSoundsDownloaded = true;
    }
    if (Mod::get()->getSettingValue<bool>("comments-setting") && (!m_fields->m_allSoundsDownloaded || !levelDownloaded()) && clickedMyButton()) {
        this->runAction(CCSequence::create(
           CCDelayTime::create(0.f),
           CCCallFunc::create(this, callfunc_selector(MyLevelInfoLayer::openComments)),
           nullptr
        ));
    }

    tryToStartLevel(true);
}

void MyLevelInfoLayer::openComments() {
    onInfo(nullptr);
    openedComments() = true;
}

void MyLevelInfoLayer::levelDownloadFailed(int response) {
    LevelInfoLayer::levelDownloadFailed(response);
    if (clickedMyButton()) {
        this->runAction(CCSequence::create(
            CCDelayTime::create(0.1f),
            CCCallFunc::create(this, callfunc_selector(MyLevelInfoLayer::closeComments)),
            nullptr
        ));
    }
}

void MyLevelInfoLayer::closeComments() {
    auto infoLayer = getParent()->getChildByID("InfoLayer");
    if (infoLayer && openedComments()) {
        cast::typeinfo_cast<InfoLayer*>(infoLayer)->onClose(nullptr);
        openedComments() = false;
    }
}

void MyLevelInfoLayer::tryToStartLevel(bool fromOnEnterTransition) {
    //log::debug("tryToStartLevel, allSW: {}, lvlD: {}, clickMB: {}, onEnterTransP: {}, fromEnterTrans: {}",
    //       m_fields->m_allSoundsDownloaded, levelDownloaded(), clickedMyButton, onEnterTransPlayed(), fromOnEnterTransition);

    if (m_fields->m_allSoundsDownloaded && levelDownloaded() && clickedMyButton() && !(onEnterTransPlayed() && fromOnEnterTransition)) {
        if (fromOnEnterTransition) {
            onEnterTransPlayed() = true;
        }

        this->runAction(CCSequence::create(
            CCDelayTime::create(0.f),
            CCCallFunc::create(this, callfunc_selector(MyLevelInfoLayer::tempOnPlay)),
            nullptr
        ));
    }

    if (fromOnEnterTransition) {
        onEnterTransPlayed() = true;
    }
}

// Spusti se po nacteni levelu ktery byl smazan (get it tlacitko je visible)
void MyLevelInfoLayer::levelDownloadFinished(GJGameLevel *level) {
    LevelInfoLayer::levelDownloadFinished(level);
    levelDownloaded() = true;
    static_cast<MyCustomSongWidget*>(m_songWidget)->tryStartDownload();
    tryToStartLevel(false);
}

void MyLevelInfoLayer::tempOnPlay() {
    if (!levelStarted()) {
        levelStarted() = true;
        onPlay(nullptr);
    }
}

void MyLevelInfoLayer::onPlay(CCObject* sender) {
    log::debug("onPLay hook");
    clickedMyButton() = false;
    LevelInfoLayer::onPlay(sender);
}

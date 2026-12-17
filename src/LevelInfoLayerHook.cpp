#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"

#include "CustomSongWidgetHook.hpp"
#include "LevelCellHook.hpp"

using namespace geode::prelude;

bool MyLevelInfoLayer::shouldDownloadLevel() {
    m_fields.self();
    bool result = LevelInfoLayer::shouldDownloadLevel();

    if (!Mod::get()->getSettingValue<bool>("song-download-setting")) {
        m_fields->m_allSoundsDownloaded = true;
    }

    if (!result) {
        getLevelDownloaded() = true;
        if (!m_fields->m_allSoundsDownloaded) {
            static_cast<MyCustomSongWidget*>(m_songWidget)->tryStartDownload();
        }
        tryToStartLevel();
        return false;
    }
    return true;
}

void MyLevelInfoLayer::tryOpenComments() {
    if (Mod::get()->getSettingValue<bool>("comments-setting") && (!m_fields->m_allSoundsDownloaded || !getLevelDownloaded()) && getClickedMyButton()) {
        this->runAction(CCSequence::create(
           CCDelayTime::create(0.f),
           CCCallFunc::create(this, callfunc_selector(MyLevelInfoLayer::openComments)),
           nullptr
        ));
    }
}

void MyLevelInfoLayer::openComments() {
    onInfo(nullptr);
    getOpenedComments() = true;
}

void MyLevelInfoLayer::onEnterTransitionDidFinish() {
    LevelInfoLayer::onEnterTransitionDidFinish();
    tryOpenComments();
}

void MyLevelInfoLayer::levelDownloadFailed(int response) {
    LevelInfoLayer::levelDownloadFailed(response);
    if (getClickedMyButton()) {
        this->runAction(CCSequence::create(
            CCDelayTime::create(0.1f),
            CCCallFunc::create(this, callfunc_selector(MyLevelInfoLayer::closeComments)),
            nullptr
        ));
    }
}

void MyLevelInfoLayer::closeComments() {
    auto infoLayer = getParent()->getChildByID("InfoLayer");
    if (infoLayer && getOpenedComments()) {
        cast::typeinfo_cast<InfoLayer*>(infoLayer)->onClose(nullptr);
        getOpenedComments() = false;
    }
}

void MyLevelInfoLayer::tryToStartLevel() {
    if (m_fields->m_allSoundsDownloaded && getLevelDownloaded() && getClickedMyButton()) {
        this->runAction(CCSequence::create(
            CCDelayTime::create(0.f),
            CCCallFunc::create(this, callfunc_selector(MyLevelInfoLayer::tempOnPlay)),
            nullptr
        ));
    }
}

void MyLevelInfoLayer::levelDownloadFinished(GJGameLevel *level) {
    LevelInfoLayer::levelDownloadFinished(level);
    getLevelDownloaded() = true;
    static_cast<MyCustomSongWidget*>(m_songWidget)->tryStartDownload();
    tryToStartLevel();
}

void MyLevelInfoLayer::tempOnPlay() {
    if (!m_fields->levelStarted) {
        m_fields->levelStarted = true;
        onPlay(nullptr);
    }
}

void MyLevelInfoLayer::onPlay(CCObject* sender) {
    log::debug("onPLay hook");
    getClickedMyButton() = false;
    LevelInfoLayer::onPlay(sender);
}

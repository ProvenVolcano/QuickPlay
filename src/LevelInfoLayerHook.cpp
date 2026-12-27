#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"

#include "CustomSongWidgetHook.hpp"
#include "LevelCellHook.hpp"

using namespace geode::prelude;

bool MyLevelInfoLayer::init(GJGameLevel *level, bool challenge) {
    if (!LevelInfoLayer::init(level, challenge)) {
        return false;
    }
    if (getFromMyButton()) {
        m_fields->clickedMyButton = true;
        getFromMyButton() = false;
        static_cast<MyCustomSongWidget*>(m_songWidget)->m_fields->infoLayer = this;
    }
    return true;
}

void MyLevelInfoLayer::tryOpenComments() {
    if (!m_fields->openedComments && Mod::get()->getSettingValue<bool>("comments-setting") && (!m_fields->m_allSoundsDownloaded || !m_fields->levelDownloaded) && m_fields->clickedMyButton) {
        m_fields->openedComments = true;
        this->runAction(CCSequence::create(
           CCDelayTime::create(0.f),
           CCCallFunc::create(this, callfunc_selector(MyLevelInfoLayer::openComments)),
           nullptr
        ));
    }
}

void MyLevelInfoLayer::openComments() {
    onInfo(nullptr);
    //getOpenedComments() = true;
}

void MyLevelInfoLayer::onEnterTransitionDidFinish() {
    LevelInfoLayer::onEnterTransitionDidFinish();

    bool playBtnVisible = false;
    if (m_playBtnMenu) {
        playBtnVisible = m_playBtnMenu->isVisible();
    }

    if (!Mod::get()->getSettingValue<bool>("song-download-setting")) {
        m_fields->m_allSoundsDownloaded = true;
    }

    if (playBtnVisible) {
        m_fields->levelDownloaded = true;
        if (!m_fields->m_allSoundsDownloaded) {
            if (auto myCustomSW = static_cast<MyCustomSongWidget*>(m_songWidget)) {
                myCustomSW->tryStartDownload();
            }
        }
        tryToStartLevel();
    }

    tryOpenComments();
}

void MyLevelInfoLayer::levelDownloadFailed(int response) {
    LevelInfoLayer::levelDownloadFailed(response);
    if (m_fields->clickedMyButton && m_fields->openedComments) {
        //getClickedMyButton() = false;
        this->runAction(CCSequence::create(
            CCDelayTime::create(0.1f),
            CCCallFunc::create(this, callfunc_selector(MyLevelInfoLayer::closeComments)),
            nullptr
        ));
    }
}

void MyLevelInfoLayer::closeComments() {
    auto infoLayer = getParent()->getChildByID("InfoLayer");
    if (infoLayer) {
        if (auto infoLayerCast = cast::typeinfo_cast<InfoLayer*>(infoLayer)) {
            infoLayerCast->onClose(nullptr);
            //getOpenedComments() = false;
        }
    }
}

void MyLevelInfoLayer::tryToStartLevel() {
    //log::debug("TRY START, allSD: {}, lvlD: {}, clickedMB: {}", m_fields->m_allSoundsDownloaded, getLevelDownloaded(), getClickedMyButton());
    if (m_fields->m_allSoundsDownloaded && m_fields->levelDownloaded && m_fields->clickedMyButton) {
        log::debug("tryToStart pass");
        //getClickedMyButton() = false;
        //m_fields->clickedMyButton = false;
        this->runAction(CCSequence::create(
            CCDelayTime::create(0.f),
            CCCallFunc::create(this, callfunc_selector(MyLevelInfoLayer::tempOnPlay)),
            nullptr
        ));
    }
}

void MyLevelInfoLayer::levelDownloadFinished(GJGameLevel *level) {
    LevelInfoLayer::levelDownloadFinished(level);
    m_fields->levelDownloaded = true;
    if (auto myCustomSW = static_cast<MyCustomSongWidget*>(m_songWidget)) {
        myCustomSW->tryStartDownload();
    }
    tryToStartLevel();
}

void MyLevelInfoLayer::tempOnPlay() {
    log::debug("tempOnPlay");
    if (m_fields->clickedMyButton) {
        onPlay(nullptr);
        m_fields->clickedMyButton = false;
    }
}

void MyLevelInfoLayer::skipLoadSavePopup() {
    m_loadPlatformerSave = true;
    m_fields->clickedMyButton = false;
    //getClickedMyButton() = false;
    onPlay(nullptr);
}

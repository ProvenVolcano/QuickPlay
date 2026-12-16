#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"
#include "LevelCellHook.hpp"
#include "CustomSongWidgetHook.hpp"

using namespace geode::prelude;

bool MyCustomSongWidget::init(SongInfoObject *songInfo, CustomSongDelegate *songDelegate, bool showSongSelect, bool showPlayMusic,
          bool showDownload, bool isRobtopSong, bool unkBool, bool isMusicLibrary, int unk, bool unkBool2, bool unkBool3) {

    log::debug("csw init hook");
    if (!CustomSongWidget::init(songInfo, songDelegate, showSongSelect, showPlayMusic, showDownload, isRobtopSong,
            unkBool, isMusicLibrary, unk, unkBool2, unkBool3)) {

        return false;
    }
    return true;
}

bool MyCustomSongWidget::setAllSoundsDownloaded() {
    auto temp = static_cast<MyLevelInfoLayer*>(cast::typeinfo_cast<LevelInfoLayer*>(this->getParent()));
    if (temp != nullptr) {
        temp->m_fields->m_allSoundsDownloaded = true;
        return true;
    }
    return false;
}

void MyCustomSongWidget::activateDownloadButton() {
    if (m_downloadBtn->isVisible() && getClickedMyButton() && getLevelDownloaded() && Mod::get()->getSettingValue<bool>("song-download-setting")) {
        m_downloadBtn->activate();
    }
}

void MyCustomSongWidget::tryCheckStartLevel() {
    if (!m_downloadBtn->isVisible() && !m_cancelDownloadBtn->isVisible() && getClickedMyButton() && getLevelDownloaded()) {
        log::debug("tryCheckStartLevel IF PASSED");
        if (setAllSoundsDownloaded()) {
            log::debug("setAllSD passed");
            static_cast<MyLevelInfoLayer*>(cast::typeinfo_cast<LevelInfoLayer*>(this->getParent()))->tryToStartLevel();
        }
    }
}

void MyCustomSongWidget::updateSongInfo() {
    CustomSongWidget::updateSongInfo();
    log::debug("updateSongInfo hook");
    tryCheckStartLevel();
}

void MyCustomSongWidget::downloadAssetFinished(int id, GJAssetType type) {
    CustomSongWidget::downloadAssetFinished(id, type);
    log::debug("downloadAssetFinsihed hook");

    activateDownloadButton();
}

void MyCustomSongWidget::updateWithMultiAssets(std::string songList, std::string sfxList, int bytes) {
    CustomSongWidget::updateWithMultiAssets(songList, sfxList, bytes);
    log::debug("updateWithMultiAssets hook");

    activateDownloadButton();
}

void MyCustomSongWidget::tryStartDownload() {
    log::debug("tryStartDownload");
    activateDownloadButton();
    tryCheckStartLevel();
}

void MyCustomSongWidget::onCancelDownload(CCObject *sender) {
    log::debug("onCancelDownload hook");
    getClickedMyButton() = false;
    CustomSongWidget::onCancelDownload(sender);
}

void MyCustomSongWidget::updateError(GJSongError errorType) {
    log::debug("musicActionFailed hook");
    CustomSongWidget::updateError(errorType);

    closeCommentsWrapper();
}

void MyCustomSongWidget::closeComments() {
    auto infoLayer = getParent()->getParent()->getChildByID("InfoLayer");
    if (infoLayer && getOpenedComments()) {
        cast::typeinfo_cast<InfoLayer*>(infoLayer)->onClose(nullptr);
        getOpenedComments() = false;
    }
}

void MyCustomSongWidget::closeCommentsWrapper() {
    if (getClickedMyButton()) {
        this->runAction(CCSequence::create(
            CCDelayTime::create(0.f),
            CCCallFunc::create(this, callfunc_selector(MyCustomSongWidget::closeComments)),
            nullptr
        ));
    }
}

void MyCustomSongWidget::downloadSongFailed(int id, GJSongError errorType) {
    log::debug("downSongFailed");
    CustomSongWidget::downloadSongFailed(id, errorType);
    closeCommentsWrapper();
}


void MyCustomSongWidget::downloadSFXFailed(int id, GJSongError errorType) {
    log::debug("downSFXFailed");
    CustomSongWidget::downloadSFXFailed(id, errorType);
    closeCommentsWrapper();
}


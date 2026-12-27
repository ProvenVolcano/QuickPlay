#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"
#include "LevelCellHook.hpp"
#include "CustomSongWidgetHook.hpp"

using namespace geode::prelude;

bool MyCustomSongWidget::setAllSoundsDownloaded() {
    //auto temp = static_cast<MyLevelInfoLayer*>(cast::typeinfo_cast<LevelInfoLayer*>(getParent()));
    if (m_fields->infoLayer) {
        m_fields->infoLayer->m_fields->m_allSoundsDownloaded = true;
        return true;
    }
    return false;
}

void MyCustomSongWidget::activateDownloadButton() {
    if (m_fields->infoLayer && m_downloadBtn->isVisible() && m_fields->infoLayer->m_fields->clickedMyButton &&  m_fields->infoLayer->m_fields->levelDownloaded && Mod::get()->getSettingValue<bool>("song-download-setting")) {
        m_downloadBtn->activate();
    }
}

void MyCustomSongWidget::tryCheckStartLevel() {
    if (m_fields->infoLayer && !m_downloadBtn->isVisible() && !m_cancelDownloadBtn->isVisible() &&
        m_fields->infoLayer->m_fields->clickedMyButton &&  m_fields->infoLayer->m_fields->levelDownloaded && setAllSoundsDownloaded()) {
        m_fields->infoLayer->tryToStartLevel();
    }
}

void MyCustomSongWidget::updateSongInfo() {
    CustomSongWidget::updateSongInfo();
    tryCheckStartLevel();
}

void MyCustomSongWidget::downloadAssetFinished(int id, GJAssetType type) {
    CustomSongWidget::downloadAssetFinished(id, type);
    activateDownloadButton();
}

void MyCustomSongWidget::updateWithMultiAssets(std::string songList, std::string sfxList, int bytes) {
    CustomSongWidget::updateWithMultiAssets(songList, sfxList, bytes);
    activateDownloadButton();
}

void MyCustomSongWidget::tryStartDownload() {
    activateDownloadButton();
    tryCheckStartLevel();
}

void MyCustomSongWidget::onCancelDownload(CCObject *sender) {
    //getClickedMyButton() = false;
    m_fields->infoLayer->m_fields->clickedMyButton = false;
    CustomSongWidget::onCancelDownload(sender);
}

void MyCustomSongWidget::updateError(GJSongError errorType) {
    CustomSongWidget::updateError(errorType);
    closeCommentsWrapper();
}

void MyCustomSongWidget::closeComments() {
    auto infoLayer = getParent()->getParent()->getChildByID("InfoLayer");
    if (infoLayer) {
        if (auto infoLayerCast = cast::typeinfo_cast<InfoLayer*>(infoLayer)) {
            infoLayerCast->onClose(nullptr);
            //getOpenedComments() = false;
        }
    }
}

void MyCustomSongWidget::closeCommentsWrapper() {
    if (m_fields->infoLayer && m_fields->infoLayer->m_fields->clickedMyButton && m_fields->infoLayer->m_fields->openedComments) {
        //m_fields->infoLayer->m_fields->openedComments = false;
        this->runAction(CCSequence::create(
            CCDelayTime::create(0.f),
            CCCallFunc::create(this, callfunc_selector(MyCustomSongWidget::closeComments)),
            nullptr
        ));
    }
}

void MyCustomSongWidget::downloadSongFailed(int id, GJSongError errorType) {
    CustomSongWidget::downloadSongFailed(id, errorType);
    closeCommentsWrapper();
    //getClickedMyButton() = false;
    m_fields->infoLayer->m_fields->clickedMyButton = false;
}


void MyCustomSongWidget::downloadSFXFailed(int id, GJSongError errorType) {
    CustomSongWidget::downloadSFXFailed(id, errorType);
    closeCommentsWrapper();
    //getClickedMyButton() = false;
    m_fields->infoLayer->m_fields->clickedMyButton = false;
}


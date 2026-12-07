#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"
#include "LevelCellHook.hpp"
#include "CustomSongWidgetHook.hpp"

using namespace geode::prelude;

bool MyCustomSongWidget::init(SongInfoObject *songInfo, CustomSongDelegate *songDelegate, bool showSongSelect, bool showPlayMusic,
          bool showDownload, bool isRobtopSong, bool unkBool, bool isMusicLibrary, int unk, bool unkBool2,
          bool unkBool3) {

    log::debug("csw init hook");
    if (!CustomSongWidget::init(songInfo, songDelegate, showSongSelect, showPlayMusic, showDownload, isRobtopSong,
                                unkBool, isMusicLibrary, unk, unkBool2, unkBool3)) {
        return false;
    }

    this->runAction(CCSequence::create(
        CCDelayTime::create(0.f),
        CCCallFunc::create(this, callfunc_selector(MyCustomSongWidget::tryCheckStartLevel)),
        nullptr
    ));

    if (clickedMyButton && !m_cancelDownloadBtn->isVisible()) {
        this->runAction(CCSequence::create(
            CCDelayTime::create(0.f),
            CCCallFunc::create(this, callfunc_selector(MyCustomSongWidget::activateDownloadButton)),
            nullptr
        ));
    }
    return true;
}

int MyCustomSongWidget::undownloadedAssetsCount(const std::map<int, bool>& m) {
    int count = 0;
    for (const auto& kv : m) {
        if (!kv.second) {
            count++;
        }
    }
    return count;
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
    if (m_downloadBtn->isVisible() && clickedMyButton) {
        m_downloadBtn->activate();
    }
}

bool MyCustomSongWidget::checkSoundsDownloaded() {
    log::debug("Check, hasMultiAss: {}", m_fields->hasMultiAssets);
    if (!m_fields->hasMultiAssets) {
        return !m_downloadBtn->isVisible() && !m_cancelDownloadBtn->isVisible() && clickedMyButton;
    }
    return m_fields->songsDownloaded == m_fields->songCount && m_fields->sfxDownloaded == m_fields->sfxCount && clickedMyButton;
}

// Mozna zkusit neco s m_hasUndownloadedAssets
void MyCustomSongWidget::tryCheckStartLevel() {
    if (checkSoundsDownloaded()) {
        log::debug("tryCheckStartLevel IF PASSED");
        if (setAllSoundsDownloaded()) {
            log::debug("setAllSD passed");
            static_cast<MyLevelInfoLayer*>(cast::typeinfo_cast<LevelInfoLayer*>(this->getParent()))->tryToStartLevel(false);
        }
    }
}

// Tady se zjisti jestli ma vic songu
void MyCustomSongWidget::updateSongInfo() {
    CustomSongWidget::updateSongInfo();
    log::debug("updateSongInfo hook");
    if (!m_fields->checker) {
        m_fields->checker = true;

        if (!m_songs.empty() || !m_sfx.empty()) {
            m_fields->hasMultiAssets = true;
        }

        m_fields->songCount = undownloadedAssetsCount(m_songs);
        m_fields->sfxCount = undownloadedAssetsCount(m_sfx);
    }

    tryCheckStartLevel();
}

// these 2 methods fix multiple song and sfx ui downloading
void MyCustomSongWidget::downloadAssetFinished(int id, GJAssetType type) {
    CustomSongWidget::downloadAssetFinished(id, type);
    log::debug("downloadAssetFinsihed hook");

    if (type == GJAssetType::Song) {
        m_fields->songsDownloaded++;
    } else {
        m_fields->sfxDownloaded++;
    }

    activateDownloadButton();
}

// spousti updatesonginfo, kdyz ma level vic soundu
void MyCustomSongWidget::updateWithMultiAssets(std::string songList, std::string sfxList, int bytes) {
    CustomSongWidget::updateWithMultiAssets(songList, sfxList, bytes);
    log::debug("updateWithMultiAssets hook");

    activateDownloadButton();
}


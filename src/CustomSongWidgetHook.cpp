#include <Geode/Geode.hpp>

#include "LevelInfoLayerHook.hpp"
#include "LevelCellHook.hpp"
#include "CustomSongWidgetHook.hpp"

using namespace geode::prelude;

bool MyCustomSongWidget::init(SongInfoObject *songInfo, CustomSongDelegate *songDelegate, bool showSongSelect, bool showPlayMusic,
          bool showDownload, bool isRobtopSong, bool unkBool, bool isMusicLibrary, int unk, bool unkBool2,
          bool unkBool3) {

    log::debug("csw init hook");
    log::debug("Vlakno ID: {}", std::this_thread::get_id());
    if (!CustomSongWidget::init(songInfo, songDelegate, showSongSelect, showPlayMusic, showDownload, isRobtopSong,
                                unkBool, isMusicLibrary, unk, unkBool2, unkBool3)) {
        return false;
    }

    if (!m_downloadBtn->isVisible() && clickedMyButton) {
        log::debug("CSW if PASSED");
        // songy jsou stahnute -> kod na spusteni levelu
        this->runAction(CCSequence::create(
            CCDelayTime::create(0.f),
            CCCallFunc::create(this, callfunc_selector(MyCustomSongWidget::setAllSoundsDownloadedWrapper)),
            nullptr
        ));
        return true;
    }
    log::debug("CSW if NOT passed");

    // wtf does this do?
    /*if (!m_hasUndownloadedAssets) {
        auto scene = CCDirector::sharedDirector()->getRunningScene();
        log::debug("! hasUndownaAssets ");
        auto base = scene->getChildByType<LevelInfoLayer>(0);
        if (base == nullptr) return true;
        // metoda returnuje vzdy -> scena je jeste nezmenila?
        base->onPlay(nullptr);
        return true;
    }*/

    if (clickedMyButton) {
        this->runAction(CCSequence::create(
            CCDelayTime::create(0.f),
            CCCallFunc::create(this, callfunc_selector(MyCustomSongWidget::activateDownloadButton)),
            nullptr
        ));
    }
    return true;
}

void MyCustomSongWidget::setAllSoundsDownloadedWrapper() {
    setAllSoundsDownloaded();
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
    if (m_downloadBtn->isVisible()) {
        m_downloadBtn->activate();
    }
}

// Mozna zkusit neco s m_hasUndownloadedAssets
void MyCustomSongWidget::tryCheckStartLevel() {
    if (!m_downloadBtn->isVisible()) {
        log::debug("tryCheckStartLevel IF PASSED");
        if (setAllSoundsDownloaded())
        static_cast<MyLevelInfoLayer*>(cast::typeinfo_cast<LevelInfoLayer*>(this->getParent()))->tryToStartLevel(false);
    }
}

void MyCustomSongWidget::updateSongInfo() {
    log::debug("updateSongInfo hook");
    log::debug("Vlakno ID: {}", std::this_thread::get_id());
    CustomSongWidget::updateSongInfo();
    // mozna se vola moc brzo, m_download button se jeste nenacetlo, takze se level i tak spusti -> no song popup
    tryCheckStartLevel();
}

// Spusti se pri nacteni levelu s neznamou songou, po odstraneni songy a leveu a znovunacteni se uz nevola
/*void MyCustomSongWidget::loadSongInfoFinished(SongInfoObject *object) {
    CustomSongWidget::loadSongInfoFinished(object);
    log::debug("loadSongInfoFinishde hook");
    log::debug("Vlakno ID: {}", std::this_thread::get_id());

    queueInMainThread([this] {
        activateDownloadButton();
    });
}*/

// spusti se pro kazdy stazeni song a mozna SFX
/*
void MyCustomSongWidget::downloadAssetFinished(int id, GJAssetType type) {
    CustomSongWidget::downloadAssetFinished(id, type);
    log::debug("downloadAssetFinsihed hook");

    auto scene = CCDirector::sharedDirector()->getRunningScene();

    auto base = scene->getChildByType<LevelInfoLayer>(0);
    base->onPlay(nullptr);

}*/


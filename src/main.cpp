#include <Geode/Geode.hpp>

using namespace geode::prelude;

bool clickedMyButton = false;
bool fromLevelInfoLayer = false;
bool levelReadyToPlay = false;
bool checker = false;

bool allSoundDownloaded = false;
bool levelDownLoaded = false;

#include <Geode/modify/LevelCell.hpp>
class $modify(MyLevelCell, LevelCell) {
    void loadFromLevel(GJGameLevel *level) {
        LevelCell::loadFromLevel(level);

        if (level->m_levelType == GJLevelType::Editor) {
            return;
        }

        auto playButtonSprite = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");

        auto button = Button::createWithNode(
            playButtonSprite,
            [this](Button *sender) {
                // onClick = the square Get it/View button
                log::debug("Next level, Button clicked! set checker to true");
                //clickedMyButton = true;
                checker = true;
                onClick(sender);
            }
        );

        if (m_compactView) {
            button->setScale(0.345);
            button->setPosition(CCPoint(275, 25));
        } else {
            button->setScale(0.5);
            button->setPosition(CCPoint(256, 45));
        }

        auto main = this->getChildByID("main-layer");
        main->addChild(button);
    }
};

#include <Geode/modify/CustomSongWidget.hpp>
class $modify(MyCustomSongWidget, CustomSongWidget) {
    bool init(SongInfoObject *songInfo, CustomSongDelegate *songDelegate, bool showSongSelect, bool showPlayMusic,
              bool showDownload, bool isRobtopSong, bool unkBool, bool isMusicLibrary, int unk, bool unkBool2,
              bool unkBool3) {

        if (!CustomSongWidget::init(songInfo, songDelegate, showSongSelect, showPlayMusic, showDownload, isRobtopSong,
                                    unkBool, isMusicLibrary, unk, unkBool2, unkBool3)) {
            return false;
        }

        log::debug("csw init hook");
        log::debug("Vlakno ID: {}", std::this_thread::get_id());

        if (!m_downloadBtn->isVisible() && fromLevelInfoLayer) {
            log::debug("CSW if PASSED");
            fromLevelInfoLayer = false;
            // songy jsou stahnute -> kod na spusteni levelu
            levelReadyToPlay = true;
            return true;
        }

        if (fromLevelInfoLayer) fromLevelInfoLayer = false;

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

        this->runAction(CCSequence::create(
            CCDelayTime::create(0.f),
            CCCallFunc::create(this, callfunc_selector(MyCustomSongWidget::activateDownloadButton)),
            nullptr
        ));
        //activateDownloadButton();
        return true;
    }

    void activateDownloadButton() {
        if (m_downloadBtn->isVisible()) {
            m_downloadBtn->activate();
        }
    }

    // Spusti se pri nacteni levelu s neznamou songou, po odstraneni songy a leveu a znovunacteni se uz nevola
    void loadSongInfoFinished(SongInfoObject *object) {
        CustomSongWidget::loadSongInfoFinished(object);
        log::debug("loadSongInfoFinishde hook");
        log::debug("Vlakno ID: {}", std::this_thread::get_id());

        queueInMainThread([this] {
            activateDownloadButton();
        });
    }

    // spusti se pro kazdy stazeni song a mozna SFX
    /*void downloadAssetFinished(int id, GJAssetType type) {
        CustomSongWidget::downloadAssetFinished(id, type);
        log::debug("downloadAssetFinsihed hook");

        auto scene = CCDirector::sharedDirector()->getRunningScene();

        auto base = scene->getChildByType<LevelInfoLayer>(0);
        base->onPlay(nullptr);

    }*/
};

#include <Geode/modify/LevelInfoLayer.hpp>
class $modify(MyLevelInfoLayer, LevelInfoLayer) {

    bool init(GJGameLevel* level, bool challenge) {
        fromLevelInfoLayer = true;
        if (!LevelInfoLayer::init(level, challenge) /*|| !clickedMyButton*/) {
            fromLevelInfoLayer = false;
            return false;
        }
        log::debug("LevelInfoLayer init");
        log::debug("Vlakno ID: {}", std::this_thread::get_id());
        //clickedMyButton = false;

        return true;

    }

    void onEnterTransitionDidFinish() {
        LevelInfoLayer::onEnterTransitionDidFinish();
        log::debug("on enter transition did finish");
        log::debug("Vlakno ID: {}", std::this_thread::get_id());
        tryToStartLevel();
        /*log::debug("tryToStartLevel, lvlReady: {}, checker: {}", levelReadyToPlay, checker);
        if (levelReadyToPlay && checker) {
            log::debug("tryToStartLevel IF PASSED");
            levelReadyToPlay = false;
            checker = false;
            onPlay(nullptr);
        }
        checker = false;*/
    }

    void tryToStartLevel() {
        log::debug("tryToStartLevel, lvlReady: {}, checker: {}", levelReadyToPlay, checker);
        if (levelReadyToPlay && checker) {
            log::debug("tryToStartLevel IF PASSED");
            levelReadyToPlay = false;
            checker = false;
            onPlay(nullptr);
        }
        checker = false;
    }

    // Spusti se po nacteni levelu ktery byl smazan (get it tlacitko je visible)
    virtual void levelDownloadFinished(GJGameLevel *level) {
        LevelInfoLayer::levelDownloadFinished(level);
        log::debug("levelDFinished hook");
        log::debug("Vlakno ID: {}", std::this_thread::get_id());
        tryToStartLevel();
        checker = false;
        //typeinfo_cast<CCMenuItemSpriteExtra*>(m_playBtnMenu->getChildByID("play-button"))->activate();

    }

    void onPlay(CCObject* sender) {
        log::debug("onPLay hook, checker: '{}'", checker);
        log::debug("Vlakno ID: {}", std::this_thread::get_id());
        LevelInfoLayer::onPlay(sender);
    }
};

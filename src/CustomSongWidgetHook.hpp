#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/CustomSongWidget.hpp>

using namespace geode::prelude;

class $modify(MyCustomSongWidget, CustomSongWidget) {
    bool init(SongInfoObject *songInfo, CustomSongDelegate *songDelegate, bool showSongSelect, bool showPlayMusic,
              bool showDownload, bool isRobtopSong, bool unkBool, bool isMusicLibrary, int unk, bool unkBool2,
              bool unkBool3);

    void tryStartDownload();

    void activateDownloadButton();

    bool setAllSoundsDownloaded();

    void tryCheckStartLevel();

    void updateSongInfo();

    void downloadAssetFinished(int id, GJAssetType type);

    void updateWithMultiAssets(std::string songList, std::string sfxList, int bytes);

    void onCancelDownload(CCObject* sender);

    void updateError(GJSongError errorType);

    void closeComments();

    void closeCommentsWrapper();

    void downloadSongFailed(int id, GJSongError errorType) override;

    void downloadSFXFailed(int id, GJSongError errorType) override;
};


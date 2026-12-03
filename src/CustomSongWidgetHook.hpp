#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/CustomSongWidget.hpp>

using namespace geode::prelude;

class $modify(MyCustomSongWidget, CustomSongWidget) {
    bool init(SongInfoObject *songInfo, CustomSongDelegate *songDelegate, bool showSongSelect, bool showPlayMusic,
              bool showDownload, bool isRobtopSong, bool unkBool, bool isMusicLibrary, int unk, bool unkBool2,
              bool unkBool3);

    void activateDownloadButton();

    //void loadSongInfoFinished(SongInfoObject *object) override;

    bool setAllSoundsDownloaded();

    void tryCheckStartLevel();

    void setAllSoundsDownloadedWrapper();

    void updateSongInfo();

    //void downloadAssetFinished(int id, GJAssetType type);
};


#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/CustomSongWidget.hpp>

using namespace geode::prelude;

class $modify(MyCustomSongWidget, CustomSongWidget) {
    bool init(SongInfoObject *songInfo, CustomSongDelegate *songDelegate, bool showSongSelect, bool showPlayMusic,
              bool showDownload, bool isRobtopSong, bool unkBool, bool isMusicLibrary, int unk, bool unkBool2,
              bool unkBool3);

    struct Fields {
        bool hasMultiAssets = false;
        bool checker = false;
        int songCount;
        int sfxCount;
        int songsDownloaded = 0;
        int sfxDownloaded = 0;
    };

    int undownloadedAssetsCount(const std::map<int, bool>& m);

    void activateDownloadButton();

    bool setAllSoundsDownloaded();

    void tryCheckStartLevel();

    void updateSongInfo();

    void downloadAssetFinished(int id, GJAssetType type);

    void updateWithMultiAssets(std::string songList, std::string sfxList, int bytes);

    bool checkSoundsDownloaded();
};


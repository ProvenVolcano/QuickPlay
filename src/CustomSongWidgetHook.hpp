#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/CustomSongWidget.hpp>

using namespace geode::prelude;

class $modify(MyCustomSongWidget, CustomSongWidget) {
    bool init(SongInfoObject *songInfo, CustomSongDelegate *songDelegate, bool showSongSelect, bool showPlayMusic,
              bool showDownload, bool isRobtopSong, bool unkBool, bool isMusicLibrary, int unk, bool unkBool2,
              bool unkBool3);

    void activateDownloadButton() const;

    // Spusti se pri nacteni levelu s neznamou songou, po odstraneni songy a leveu a znovunacteni se uz nevola
    void loadSongInfoFinished(SongInfoObject *object) override;


    void setAllSoundsDownloaded();

    // spusti se pro kazdy stazeni song a mozna SFX
    //void downloadAssetFinished(int id, GJAssetType type);
};


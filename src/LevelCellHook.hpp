#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelCell.hpp>

using namespace geode::prelude;

inline bool clickedMyButton = false;
inline bool levelDownloaded = false;
inline bool onEnterTransPlayed = false;
inline bool correctLevelCell = true;
inline bool levelStarted = false;
inline bool openedComments = false;

class $modify(MyLevelCell, LevelCell) {
    struct Fields {
        Button* myButton;
    };

    void loadFromLevel(GJGameLevel *level);
    void loadCustomLevelCell();
    void moveInfoSprites();
    void updateCellMode(int mode);
};


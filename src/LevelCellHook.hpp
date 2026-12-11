#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelCell.hpp>

using namespace geode::prelude;

inline bool clickedMyButton = false;
inline bool levelDownloaded = false;
inline bool onEnterTransPlayed = false;
inline bool correctLevelCell = true;

class $modify(MyLevelCell, LevelCell) {
    void loadFromLevel(GJGameLevel *level);
    void loadCustomLevelCell();
    void moveInfoSprites();
};


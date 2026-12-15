#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelCell.hpp>

using namespace geode::prelude;

inline bool& clickedMyButton() {
    static bool val{false};
    return val;
}

inline bool& levelDownloaded() {
    static bool val{false};
    return val;
}

inline bool& onEnterTransPlayed() {
    static bool val{false};
    return val;
}

inline bool& correctLevelCell() {
    static bool val{true};
    return val;
}

inline bool& levelStarted() {
    static bool val{false};
    return val;
}

inline bool& openedComments() {
    static bool val{false};
    return val;
}

class $modify(MyLevelCell, LevelCell) {
    struct Fields {
        Button* myButton;
    };

    void loadFromLevel(GJGameLevel *level);
    void loadCustomLevelCell();
    void moveInfoSprites();
    void updateCellMode(int mode);
};


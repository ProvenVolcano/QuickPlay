#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelCell.hpp>

using namespace geode::prelude;

/*inline bool& getClickedMyButton() {
    static bool val{false};
    return val;
}

inline bool& getLevelDownloaded() {
    static bool val{false};
    return val;
}

inline bool& getOpenedComments() {
    static bool val{false};
    return val;
}

inline bool& getLevelStarted() {
    static bool val{true};
    return val;
}
*/

inline bool& getFromMyButton() {
    static bool val{false};
    return val;
}

class $modify(MyLevelCell, LevelCell) {
    struct Fields {
        Button* myButton;
        bool correctLevelCell = true;
    };

    void loadFromLevel(GJGameLevel *level);
    void loadCustomLevelCell();
    void moveInfoSprites();
    void updateCellMode(int mode);
    void moveLevelSizeLabel();

    static void onModify(auto& self) {
        if (!self.setHookPriorityAfterPost("LevelCell::loadFromLevel", "hiimjustin000.integrated_demonlist")) {
            log::warn("Failed to set hook priority.");
        }
    }
};


#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelCell.hpp>

using namespace geode::prelude;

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


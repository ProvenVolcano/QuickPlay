#include <Geode/Geode.hpp>

#include "LevelCellHook.hpp"

using namespace geode::prelude;

void MyLevelCell::loadFromLevel(GJGameLevel *level) {

    LevelCell::loadFromLevel(level);
    log::debug("Levelcell loadFromLevel Vlakno ID: {}", std::this_thread::get_id());
    clickedMyButton = false;
    onEnterTransPlayed = false;

    if (level->m_levelType == GJLevelType::Editor) {
        return;
    }

    auto playButtonSprite = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");

    auto button = Button::createWithNode(
        playButtonSprite,
        [this](Button *sender) {
            // onClick = the square Get it/View button
            log::debug("! Next level Button clicked !");
            log::debug("Vlakno ID: {}", std::this_thread::get_id());
            clickedMyButton = true;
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


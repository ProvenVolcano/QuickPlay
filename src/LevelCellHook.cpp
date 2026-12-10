#include <Geode/Geode.hpp>

#include "LevelCellHook.hpp"

using namespace geode::prelude;

void MyLevelCell::loadFromLevel(GJGameLevel *level) {

    clickedMyButton = false;
    onEnterTransPlayed = false;
    levelDownloaded = false;
    levelStarted = false;

    LevelCell::loadFromLevel(level);
    log::debug("Levelcell loadFromLevel Daily ID: {}", level->m_dailyID.value());

    if (level->m_levelType == GJLevelType::Editor || level->m_dailyID.value() > 0) {
        return;
    }

    auto playButtonSprite = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");

    auto button = Button::createWithNode(
        playButtonSprite,
        [this](Button *sender) {
            // onClick = the square Get it/View button
            log::debug("! Next level Button clicked !");
            clickedMyButton = true;
            onClick(sender);
        }
    );

    if (m_compactView) {
        button->setScale(0.5);
        button->setPosition(CCPoint(42, -135));
        m_button->setPositionX(-1);
        m_button->setScale(0.625);
        m_button->m_baseScale = 0.625;
    } else {
        button->setScale(0.6);
        button->setPosition(CCPoint(34.5, -101));
        m_button->setPosition(CCPoint(34.5, -141));
        m_button->setScale(0.775);
        m_button->m_baseScale = 0.775;
    }

    if (m_toggler) {
        m_toggler->setPositionX(-4.5);
    }

    m_mainMenu->addChild(button);
}


#include <Geode/Geode.hpp>

#include "LevelCellHook.hpp"

using namespace geode::prelude;

void MyLevelCell::loadFromLevel(GJGameLevel *level) {

    clickedMyButton = false;
    onEnterTransPlayed = false;
    levelDownloaded = false;
    correctLevelCell = true;

    if (level->m_levelType == GJLevelType::Editor || level->m_dailyID.value() > 0) {
        correctLevelCell = false;
    }

    LevelCell::loadFromLevel(level);
    log::debug("Levelcell loadFromLevel Daily ID: {}", level->m_dailyID.value());

    if (!correctLevelCell) {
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
        button->setPosition(CCPoint(38, -101));
        m_button->setPosition(CCPoint(38, -141));
        m_button->setScale(0.75);
        m_button->m_baseScale = 0.75;

        auto down_label = getChildByIDRecursive("downloads-label");
        down_label->setPositionX(down_label->getPositionX() - 7);

        auto down_icon = getChildByIDRecursive("downloads-icon");
        down_icon->setPositionX(down_icon->getPositionX() - 7);

        auto likes_label = getChildByIDRecursive("likes-label");
        likes_label->setPositionX(likes_label->getPositionX() - 12);

        auto likes_icon= getChildByIDRecursive("likes-icon");
        likes_icon->setPositionX(likes_icon->getPositionX() - 12);
    }

    if (m_toggler) {
        m_toggler->setPositionX(-4.5);
    }

    m_mainMenu->addChild(button);
}

void MyLevelCell::moveOrbs() {
    auto orbs_label = getChildByIDRecursive("orbs-label");
    auto orbs_icon = getChildByIDRecursive("orbs-icon");

    if (!orbs_icon || !orbs_label) return;

    orbs_label->setPositionX(orbs_label->getPositionX() - 23);
    orbs_icon->setPositionX(orbs_icon->getPositionX() - 21);
}

void MyLevelCell::loadCustomLevelCell() {
    LevelCell::loadCustomLevelCell();
    if (correctLevelCell && !m_compactView) {
        moveOrbs();
    }
}

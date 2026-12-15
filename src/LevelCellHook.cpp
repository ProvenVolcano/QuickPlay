#include <Geode/Geode.hpp>

#include "LevelCellHook.hpp"

using namespace geode::prelude;

void MyLevelCell::loadFromLevel(GJGameLevel *level) {

    correctLevelCell() = true;

    if (level->m_levelType == GJLevelType::Editor || level->m_dailyID.value() > 0) {
        correctLevelCell() = false;
    }

    log::debug("loadFromLevel");
    LevelCell::loadFromLevel(level);

    if (!correctLevelCell() || m_mainMenu->getChildByIDRecursive("recall-container-sprite") || !m_button) {
        return;
    }

    auto playButtonSprite = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");

    m_fields->myButton = Button::createWithNode(
        playButtonSprite,
        [this](Button *sender) {
            log::debug("! Next level Button clicked !");
            clickedMyButton() = true;
            // onClick doesn't work when myButton is in Fields.
            auto viewButton = m_mainMenu->getChildByID("view-button");
            if (viewButton) {
                cast::typeinfo_cast<CCMenuItemSpriteExtra*>(viewButton)->activate();
            } else {
                cast::typeinfo_cast<CCMenuItemSpriteExtra*>(m_mainMenu->getChildByIndex(0))->activate();
            }
        }
    );

    if (m_compactView) {
        m_fields->myButton->setScale(0.5);
        m_fields->myButton->setPosition(CCPoint(42, -135));
        m_button->setPositionX(-1);
        m_button->setScale(0.625);
        m_button->m_baseScale = 0.625;
    } else {
        m_fields->myButton->setScale(0.6);
        m_fields->myButton->setPosition(CCPoint(38, -101));
        m_button->setPosition(CCPoint(38, -141));
        m_button->setScale(0.75);
        m_button->m_baseScale = 0.75;
    }

    if (m_toggler) {
        if (m_compactView) {
            m_toggler->setPositionX(-30.5);
            m_toggler->setScale(0.8);
        } else {
            m_toggler->setPositionX(-2);
        }
    }

    m_mainMenu->addChild(m_fields->myButton);
}

void MyLevelCell::moveInfoSprites() {
    auto orbs_label = getChildByIDRecursive("orbs-label");
    auto orbs_icon = getChildByIDRecursive("orbs-icon");
    auto down_label = getChildByIDRecursive("downloads-label");
    auto down_icon = getChildByIDRecursive("downloads-icon");
    auto likes_label = getChildByIDRecursive("likes-label");
    auto likes_icon= getChildByIDRecursive("likes-icon");

    if (!orbs_icon || !orbs_label || !down_label || !down_icon || !likes_label || !likes_icon) return;

    down_label->setPositionX(down_label->getPositionX() - 7);
    down_icon->setPositionX(down_icon->getPositionX() - 7);

    likes_label->setPositionX(likes_label->getPositionX() - 12);
    likes_icon->setPositionX(likes_icon->getPositionX() - 12);

    orbs_label->setPositionX(orbs_label->getPositionX() - 23);
    orbs_icon->setPositionX(orbs_icon->getPositionX() - 21);
}

void MyLevelCell::loadCustomLevelCell() {
    LevelCell::loadCustomLevelCell();
    if (correctLevelCell() && !m_compactView && !m_mainMenu->getChildByIDRecursive("recall-container-sprite")) {
        moveInfoSprites();
    }
}

void MyLevelCell::updateCellMode(int mode) {
    LevelCell::updateCellMode(mode);
    log::debug("updateCellMode: {}", mode);
    if ((mode == 1 || mode == 2) && m_fields->myButton && m_fields->myButton->isVisible()) {
        m_fields->myButton->setVisible(false);
    } else if (mode == 0 && m_fields->myButton && !m_fields->myButton->isVisible()) {
        m_fields->myButton->setVisible(true);
    }
}

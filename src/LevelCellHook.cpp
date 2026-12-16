#include <Geode/Geode.hpp>

#include "LevelCellHook.hpp"

using namespace geode::prelude;

void MyLevelCell::loadFromLevel(GJGameLevel *level) {

    if (level->m_levelType == GJLevelType::Editor || level->m_dailyID.value() > 0) {
        m_fields->correctLevelCell = false;
    }

    log::debug("loadFromLevel");
    LevelCell::loadFromLevel(level);

    if (!m_fields->correctLevelCell || m_mainMenu->getChildByIDRecursive("recall-container-sprite") || !m_button) {
        return;
    }

    auto playButtonSprite = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");

    m_fields->myButton = Button::createWithNode(
        playButtonSprite,
        [this](Button *sender) {
            log::debug("! Next level Button clicked !");
            getClickedMyButton() = true;

            auto viewButton = m_mainMenu->getChildByID("view-button");
            if (viewButton) {
                cast::typeinfo_cast<CCMenuItemSpriteExtra*>(viewButton)->activate();
            } else {
                cast::typeinfo_cast<CCMenuItemSpriteExtra*>(m_mainMenu->getChildByIndex(0))->activate();
            }
        }
    );

    auto defButtonPosition = m_button->getPosition();

    if (m_compactView) {
        m_fields->myButton->setScale(0.5f);
        m_fields->myButton->setPosition(defButtonPosition + CCPoint(8.5f, 0)); // 42, -135
        m_button->setPositionX(defButtonPosition.x - 35.5f); // x: -1
        m_button->setScale(0.625f);
        m_button->m_baseScale = 0.625f;
    } else {
        m_fields->myButton->setScale(0.6f);
        m_fields->myButton->setPosition(defButtonPosition + CCPoint(8.5f, 14)); // 38, -101
        m_button->setPosition(defButtonPosition + CCPoint(8.5f, -26)); // 38, -141
        m_button->setScale(0.75f);
        m_button->m_baseScale = 0.75f;
    }

    if (m_toggler) {
        float togglerX = m_toggler->getPositionX();
        if (m_compactView) {
            m_toggler->setPositionX(togglerX - 23); // -30.5
            m_toggler->setScale(0.8f);
        } else {
            m_toggler->setPositionX(togglerX + 22.5f); // x: 2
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
    if (m_fields->correctLevelCell && !m_compactView && !m_mainMenu->getChildByIDRecursive("recall-container-sprite")) {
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

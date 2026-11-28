#include <Geode/Geode.hpp>

using namespace geode::prelude;

#include <Geode/modify/LevelCell.hpp>
class $modify(MyLevelCell, LevelCell) {

	void loadFromLevel(GJGameLevel* level) {

		LevelCell::loadFromLevel(level);

        if (level->m_levelType == GJLevelType::Editor) {
            return;
        }

        auto playButtonSprite = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");

        auto button = Button::createWithNode(
            playButtonSprite,
            [this](Button* sender) {
                // onClick = the square Get it/View button
                this->onClick(sender);
                log::debug("Button clicked!");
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
};
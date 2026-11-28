#include <Geode/Geode.hpp>

using namespace geode::prelude;

#include <Geode/modify/LevelCell.hpp>
class $modify(MyLevelCell, LevelCell) {

	void loadFromLevel(GJGameLevel* level) {

		LevelCell::loadFromLevel(level);

		auto playButton = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");
		playButton->setScale(0.5);
		playButton->setPosition(CCPoint(256, 45));
		auto main = this->getChildByID("main-layer");
		main->addChild(playButton);

	}

};
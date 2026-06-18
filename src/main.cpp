#include <Geode/modify/LikeItemLayer.hpp>

using namespace geode::prelude;

int nodeIDsMajorVersion = -1;
int nodeIDsMinorVersion = -1;
bool calledAlready = false;

$on_game(ModsLoaded) {
	const Mod* nodeIDs = Loader::get()->getLoadedMod("geode.node-ids");
	if (!nodeIDs) return;
	const VersionInfo nodeIDsVersion = nodeIDs->getVersion();
	nodeIDsMajorVersion = static_cast<int>(nodeIDsVersion.getMajor());
	nodeIDsMinorVersion = static_cast<int>(nodeIDsVersion.getMinor());
}

class $modify(MyLikeItemLayer, LikeItemLayer) {
	static void onModify(auto & self) {
		(void) self.setHookPriority("LikeItemLayer::init", -3999);
	}
	bool init(LikeItemType type, int p1, int p2) {
		if (!LikeItemLayer::init(type, p1, p2)) return false;
		if (type == LikeItemType::Unknown) return true;
		if (!Mod::get()->getSettingValue<bool>("enabled")) return true;
		if (!Mod::get()->getSettingValue<bool>("comments") && (type == LikeItemType::AccountComment || type == LikeItemType::Comment)) return true;
		if (!m_mainLayer || !m_buttonMenu) return true;

		CCNode* likeButtonNode = m_mainLayer->querySelector("action-menu > like-button");
		CCNode* dislikeButtonNode = m_mainLayer->querySelector("action-menu > dislike-button");
		CCNode* likeDislikeParent = m_mainLayer->getChildByID("action-menu");

		if (!likeButtonNode || !dislikeButtonNode || !likeDislikeParent) return true;

		CCMenuItemSpriteExtra* likeButton = typeinfo_cast<CCMenuItemSpriteExtra*>(likeButtonNode);
		CCMenuItemSpriteExtra* dislikeButton = typeinfo_cast<CCMenuItemSpriteExtra*>(dislikeButtonNode);

		if (!likeButton || !dislikeButton) return true;

		CCSprite* fuckYouSprite = CCSprite::create("logo.png"_spr);
		CircleButtonSprite* fuckYouCircle = CircleButtonSprite::create(fuckYouSprite);
		fuckYouCircle->setScale(1.2f);
		CCMenuItemSpriteExtra* middleFingerButton = CCMenuItemSpriteExtra::create(fuckYouCircle, this, menu_selector(MyLikeItemLayer::onFuckYou));
		fuckYouSprite->setScale(.325f);

		middleFingerButton->setID("you-are-fuck-map-button"_spr);
		if (type == LikeItemType::LevelList) middleFingerButton->setUserObject("alphalaneous.tooltips/tooltip", CCString::create("You Are Fuck Map List"));
		else if (type == LikeItemType::Level) middleFingerButton->setUserObject("alphalaneous.tooltips/tooltip", CCString::create("You Are Fuck Map"));
		else middleFingerButton->setUserObject("alphalaneous.tooltips/tooltip", CCString::create("You Are Fuck Comment"));

		if (Mod::get()->getSettingValue<bool>("fuckYouCounter")) {
			const float w = CCDirector::get()->getWinSize().width / 2.f;
			CCLabelBMFont* fuckYouCountLabel = CCLabelBMFont::create(fmt::format("\"Fuck You\" Count: {}", Mod::get()->getSavedValue<int64_t>("fuck-you-count", 0)).c_str(), "bigFont.fnt");
			fuckYouCountLabel->limitLabelWidth(150.f, 1.f, .0001f);
			fuckYouCountLabel->setID("fuck-you-count-label"_spr);
			m_mainLayer->addChild(fuckYouCountLabel);
			fuckYouCountLabel->setPosition(w, 92.f);

			CCLabelBMFont* fuckYouSpecificCountLabel = CCLabelBMFont::create(fmt::format("({}: {})", type == LikeItemType::LevelList ? "Lists" : type == LikeItemType::AccountComment ? "Profile Comments" : type == LikeItemType::Comment ? "Comments" : "Levels", type == LikeItemType::LevelList ? Mod::get()->getSavedValue<int64_t>("fuck-you-list-count", 0) : type == LikeItemType::AccountComment ? Mod::get()->getSavedValue<int64_t>("fuck-you-profile-comment-count", 0) : type == LikeItemType::Comment ? Mod::get()->getSavedValue<int64_t>("fuck-you-comment-count", 0) : Mod::get()->getSavedValue<int64_t>("fuck-you-level-count", 0)).c_str(), "bigFont.fnt");
			fuckYouSpecificCountLabel->limitLabelWidth(150.f * .6f, 1.f, .0001f);
			fuckYouSpecificCountLabel->setID("fuck-you-specific-count-label"_spr);
			m_mainLayer->addChild(fuckYouSpecificCountLabel);
			fuckYouSpecificCountLabel->setPosition(w, 78.f);
		}

		if (nodeIDsMinorVersion > 21 && nodeIDsMajorVersion > 0) {
			likeDislikeParent->addChild(middleFingerButton);
			if (Mod::get()->getSettingValue<bool>("replaceDislike")) {
				dislikeButton->setOpacity(0);
				dislikeButton->setScale(0.f);
				dislikeButton->setVisible(false);
				dislikeButton->setEnabled(false);
				dislikeButton->m_pListener = nullptr;
				dislikeButton->m_pfnSelector = nullptr;
			} else {
				dislikeButton->setZOrder(likeButton->getZOrder() + 1);
			}
			likeDislikeParent->updateLayout();
			return true;
		}

		m_buttonMenu->addChild(middleFingerButton);
		middleFingerButton->setPosition(0.f, -15.f);

		if (Mod::get()->getSettingValue<bool>("replaceDislike")) {
			middleFingerButton->setPosition(dislikeButton->getPosition());
			dislikeButton->setPosition(9122002.f, 9122002.f);
			dislikeButton->setOpacity(0);
			dislikeButton->setScale(0.f);
			dislikeButton->setVisible(false);
			dislikeButton->m_pListener = nullptr;
			dislikeButton->m_pfnSelector = nullptr;
			return true;
		}

		likeButtonNode->setPositionX(likeButtonNode->getPositionX() - 17.f);
		dislikeButtonNode->setPositionX(dislikeButtonNode->getPositionX() + 17.f);
		return true;
	}
	void onFuckYou(CCObject* sender) {
		if (this->m_itemType == LikeItemType::Unknown) return;
		Mod::get()->setSavedValue<int64_t>("fuck-you-count", Mod::get()->getSavedValue<int64_t>("fuck-you-count", 0) + 1);
		const int64_t toIncrement = (this->m_itemType == LikeItemType::LevelList ? Mod::get()->getSavedValue<int64_t>("fuck-you-list-count", 0) : this->m_itemType == LikeItemType::AccountComment ? Mod::get()->getSavedValue<int64_t>("fuck-you-profile-comment-count", 0) : this->m_itemType == LikeItemType::Comment ? Mod::get()->getSavedValue<int64_t>("fuck-you-comment-count", 0) : Mod::get()->getSavedValue<int64_t>("fuck-you-level-count", 0)) + 1;
		if (this->m_itemType == LikeItemType::Level) {
			Mod::get()->setSavedValue<int64_t>("fuck-you-level-count", toIncrement);
		} else if (this->m_itemType == LikeItemType::LevelList) {
			Mod::get()->setSavedValue<int64_t>("fuck-you-list-count", toIncrement);
		} else if (this->m_itemType == LikeItemType::AccountComment) {
			Mod::get()->setSavedValue<int64_t>("fuck-you-profile-comment-count", toIncrement);
		} else if (this->m_itemType == LikeItemType::Comment) {
			Mod::get()->setSavedValue<int64_t>("fuck-you-comment-count", toIncrement);
		}
		(void) Mod::get()->saveData();
		LikeItemLayer::triggerLike(false);
	}
};
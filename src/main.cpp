#include <Geode/Geode.hpp>
#include <Geode/modify/DailyLevelNode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

// 1. Hook LevelInfoLayer to insert the "Set Daily" button
class $modify(MyLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        auto menu = typeinfo_cast<CCMenu*>(this->getChildByID("left-side-menu"));
        if (!menu) {
            menu = typeinfo_cast<CCMenu*>(this->getChildByID("actions-menu"));
        }

        if (menu) {
            auto sprite = CCSprite::create("my_button.png"_spr);
            if (!sprite || sprite->getContentSize().width == 0) {
                sprite = CCSprite::createWithSpriteFrameName("GJ_editBtn_001.png");
            }
            if (sprite) {
                sprite->setScale(0.6f);
            }

            auto btn = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(MyLevelInfoLayer::onSetDaily)
            );
            btn->setID("set-daily-button"_spr);

            auto copyBtn = menu->getChildByID("copy-button");
            if (copyBtn) {
                menu->insertBefore(btn, copyBtn);
            } else {
                menu->addChild(btn);
            }

            menu->updateLayout();
        }

        return true;
    }

    void onSetDaily(CCObject*) {
        if (m_level) {
            Mod::get()->setSavedValue("fake-daily-id", m_level->m_levelID.value());
            
            FLAlertLayer::create(
                "Saved!",
                "This level is now set as your Daily Level!",
                "OK"
            )->show();
        }
    }
};

// 2. Hook DailyLevelNode::init with (GJGameLevel*, bool) for GD 2.2081
class $modify(MyDailyLevelNode, DailyLevelNode) {
    bool init(GJGameLevel* level, bool p1) {
        int savedID = Mod::get()->getSavedValue<int>("fake-daily-id", 0);
        if (level && savedID != 0) {
            level->m_levelID = savedID;
        }

        return DailyLevelNode::init(level, p1);
    }
};
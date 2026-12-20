
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

#include "TweakerPopup.hpp"

using namespace geode::prelude;

class $modify(GameplayTweakerEditor, EditorUI) {

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto winSize = CCDirector::get()->getWinSize();

        // Create a native Geometry Dash button
        auto sprite = ButtonSprite::create(
            "TWEAK",
            "goldFont.fnt",
            "GJ_button_01.png",
            0.7f
        );

        if (!sprite)
            return true;

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(GameplayTweakerEditor::onOpenTweaker)
        );

        if (!button)
            return true;

        button->setID("gameplay-tweaker-button"_spr);

        // Create the button menu
        auto menu = CCMenu::create();
        menu->setID("gameplay-tweaker-menu"_spr);
        menu->addChild(button);

        menu->setPosition({
            winSize.width - 55.f,
            winSize.height - 45.f
        });

        this->addChild(menu, 100);

        return true;
    }

    void onOpenTweaker(CCObject*) {
        auto popup = TweakerPopup::create(this);

        if (popup)
            popup->show();
    }
};

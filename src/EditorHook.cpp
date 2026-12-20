
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class TweakerPopup;

class $modify(GameplayTweakerEditorHook, EditorUI) {
    struct Fields {
        CCMenuItemSpriteExtra* m_tweakerButton = nullptr;
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        log::info("Gameplay Tweaker: Editor ready!");

        return true;
    }
};


#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

namespace GameplayTweaker {
    constexpr auto VERSION = "1.0.0";

    void logStartup() {
        log::info("================================");
        log::info("       GAMEPLAY TWEAKER");
        log::info("================================");
        log::info("Version: {}", VERSION);
        log::info("Developer: MorphoTheNoob");
        log::info("Initializing...");
    }
}

// Detect when the editor opens.
class $modify(GameplayTweakerEditor, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        log::info("Gameplay Tweaker: Editor opened!");

        return true;
    }
};

// Mod initialization.
$execute {
    GameplayTweaker::logStartup();
    log::info("Gameplay Tweaker loaded successfully!");
}

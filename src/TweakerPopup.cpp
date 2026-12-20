
#include "GameplayTweaker.hpp"

using namespace geode::prelude;

class TweakerPopup : public geode::Popup<> {
protected:
    EditorUI* m_editor = nullptr;
    float m_strength = 0.10f;
    bool m_isBuff = true;

    CCLabelBMFont* m_status = nullptr;

    bool setup() override {
        this->setTitle("Gameplay Tweaker");

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        m_mainLayer->addChild(menu);

        auto status = CCLabelBMFont::create(
            "Select objects in the editor",
            "bigFont.fnt"
        );

        status->setScale(0.35f);
        status->setPosition({0, 45});
        m_mainLayer->addChild(status);
        m_status = status;

        auto buff = CCMenuItemFont::create(
            "BUFF",
            this,
            menu_selector(TweakerPopup::onBuff)
        );

        auto nerf = CCMenuItemFont::create(
            "NERF",
            this,
            menu_selector(TweakerPopup::onNerf)
        );

        auto preview = CCMenuItemFont::create(
            "PREVIEW",
            this,
            menu_selector(TweakerPopup::onPreview)
        );

        auto apply = CCMenuItemFont::create(
            "APPLY",
            this,
            menu_selector(TweakerPopup::onApply)
        );

        auto undo = CCMenuItemFont::create(
            "UNDO",
            this,
            menu_selector(TweakerPopup::onUndo)
        );

        buff->setPosition({-110, 0});
        nerf->setPosition({110, 0});
        preview->setPosition({-110, -45});
        apply->setPosition({0, -45});
        undo->setPosition({110, -45});

        menu->addChild(buff);
        menu->addChild(nerf);
        menu->addChild(preview);
        menu->addChild(apply);
        menu->addChild(undo);

        return true;
    }

    std::vector<GameplayTweaker::ObjectChange> m_preview;

    void updateStatus(const char* message) {
        if (m_status)
            m_status->setString(message);
    }

    void onBuff(CCObject*) {
        m_isBuff = true;
        updateStatus("BUFF selected");
    }

    void onNerf(CCObject*) {
        m_isBuff = false;
        updateStatus("NERF selected");
    }

    void onPreview(CCObject*) {
        if (!m_editor) {
            updateStatus("Editor unavailable");
            return;
        }

        auto objects =
            GameplayTweaker::getSelectedObjects(m_editor);

        if (objects.empty()) {
            updateStatus("No objects selected");
            return;
        }

        float scale = m_isBuff
            ? 1.0f - m_strength
            : 1.0f + m_strength;

        m_preview = GameplayTweaker::createPreview(
            objects,
            scale
        );

        updateStatus("Preview generated");
    }

    void onApply(CCObject*) {
        if (m_preview.empty()) {
            updateStatus("Create a preview first");
            return;
        }

        if (GameplayTweaker::applyChanges(m_preview)) {
            updateStatus("Changes applied");
            m_preview.clear();
        }
    }

    void onUndo(CCObject*) {
        if (GameplayTweaker::undoLastChange())
            updateStatus("Changes undone");
        else
            updateStatus("Nothing to undo");
    }

public:
    static TweakerPopup* create(EditorUI* editor) {
        auto ret = new TweakerPopup();

        ret->m_editor = editor;

        if (ret->initAnchored(350.f, 220.f)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};

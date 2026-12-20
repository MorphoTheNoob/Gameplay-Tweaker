
#include "TweakerPopup.hpp"

using namespace geode::prelude;

bool TweakerPopup::init(EditorUI* editor) {
    if (!Popup::init(350.f, 220.f))
        return false;

    m_editor = editor;

    setTitle("Gameplay Tweaker");

    auto menu = CCMenu::create();
    menu->setPosition({175.f, 110.f});
    m_mainLayer->addChild(menu);

    m_status = CCLabelBMFont::create(
        "Select objects in the editor",
        "bigFont.fnt"
    );

    if (!m_status)
        return false;

    m_status->setScale(0.35f);
    m_status->setPosition({175.f, 165.f});
    m_mainLayer->addChild(m_status);

    auto buff = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("BUFF", "goldFont.fnt", "GJ_button_01.png", 0.7f),
        this,
        menu_selector(TweakerPopup::onBuff)
    );

    auto nerf = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("NERF", "goldFont.fnt", "GJ_button_01.png", 0.7f),
        this,
        menu_selector(TweakerPopup::onNerf)
    );

    auto preview = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("PREVIEW", "goldFont.fnt", "GJ_button_01.png", 0.7f),
        this,
        menu_selector(TweakerPopup::onPreview)
    );

    auto apply = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("APPLY", "goldFont.fnt", "GJ_button_01.png", 0.7f),
        this,
        menu_selector(TweakerPopup::onApply)
    );

    auto undo = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("UNDO", "goldFont.fnt", "GJ_button_01.png", 0.7f),
        this,
        menu_selector(TweakerPopup::onUndo)
    );

    if (!buff || !nerf || !preview || !apply || !undo)
        return false;

    buff->setPosition({-110.f, 35.f});
    nerf->setPosition({110.f, 35.f});

    preview->setPosition({-110.f, -25.f});
    apply->setPosition({0.f, -25.f});
    undo->setPosition({110.f, -25.f});

    menu->addChild(buff);
    menu->addChild(nerf);
    menu->addChild(preview);
    menu->addChild(apply);
    menu->addChild(undo);

    return true;
}

void TweakerPopup::updateStatus(const char* message) {
    if (m_status)
        m_status->setString(message);
}

void TweakerPopup::onBuff(CCObject*) {
    m_isBuff = true;
    updateStatus("BUFF selected");
}

void TweakerPopup::onNerf(CCObject*) {
    m_isBuff = false;
    updateStatus("NERF selected");
}

void TweakerPopup::onPreview(CCObject*) {
    if (!m_editor) {
        updateStatus("Editor unavailable");
        return;
    }

    auto objects = GameplayTweaker::getSelectedObjects(m_editor);

    if (objects.empty()) {
        updateStatus("No objects selected");
        return;
    }

    float scale = m_isBuff
        ? 1.0f - m_strength
        : 1.0f + m_strength;

    m_preview = GameplayTweaker::createPreview(objects, scale);

    if (m_preview.empty()) {
        updateStatus("Preview failed");
        return;
    }

    updateStatus("Preview generated");
}

void TweakerPopup::onApply(CCObject*) {
    if (m_preview.empty()) {
        updateStatus("Create a preview first");
        return;
    }

    if (GameplayTweaker::applyChanges(m_preview)) {
        m_preview.clear();
        updateStatus("Changes applied");
    } else {
        updateStatus("Apply failed");
    }
}

void TweakerPopup::onUndo(CCObject*) {
    if (GameplayTweaker::undoLastChange()) {
        updateStatus("Changes undone");
    } else {
        updateStatus("Nothing to undo");
    }
}

TweakerPopup* TweakerPopup::create(EditorUI* editor) {
    auto ret = new TweakerPopup();

    if (ret && ret->init(editor)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

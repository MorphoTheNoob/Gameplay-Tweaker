
#pragma once

#include <Geode/Geode.hpp>
#include "GameplayTweaker.hpp"

using namespace geode::prelude;

class TweakerPopup : public geode::Popup {
protected:
    EditorUI* m_editor = nullptr;
    float m_strength = 0.10f;
    bool m_isBuff = true;

    CCLabelBMFont* m_status = nullptr;

    std::vector<GameplayTweaker::ObjectChange> m_preview;

    bool init(EditorUI* editor);

    void updateStatus(const char* message);

    void onBuff(CCObject*);
    void onNerf(CCObject*);
    void onPreview(CCObject*);
    void onApply(CCObject*);
    void onUndo(CCObject*);

public:
    static TweakerPopup* create(EditorUI* editor);
};

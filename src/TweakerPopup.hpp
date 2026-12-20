
#pragma once

#include <Geode/Geode.hpp>
#include "GameplayTweaker.hpp"

using namespace geode::prelude;

class TweakerPopup : public Popup {
protected:
    bool init();

public:
    static TweakerPopup* create();

    void onBuff(CCObject*);
    void onNerf(CCObject*);
    void onPreview(CCObject*);
    void onApply(CCObject*);
    void onUndo(CCObject*);
};

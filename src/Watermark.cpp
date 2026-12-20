
#include "Watermark.hpp"

namespace GameplayTweaker {

CCNode* Watermark::create(
    ModificationType type,
    float strength
) {
    auto container = CCNode::create();

    if (!container)
        return nullptr;

    const char* status =
        type == ModificationType::Buffed
        ? "BUFFED"
        : "NERFED";

    auto title = CCLabelBMFont::create(
        "GAMEPLAY TWEAKER",
        "bigFont.fnt"
    );

    auto label = CCLabelBMFont::create(
        status,
        "bigFont.fnt"
    );

    char strengthText[64];

    snprintf(
        strengthText,
        sizeof(strengthText),
        "%.0f%% MODIFIED",
        strength * 100.f
    );

    auto percentage = CCLabelBMFont::create(
        strengthText,
        "bigFont.fnt"
    );

    if (!title || !label || !percentage)
        return nullptr;

    title->setScale(0.35f);
    label->setScale(0.5f);
    percentage->setScale(0.3f);

    title->setPosition({0, 20});
    label->setPosition({0, 0});
    percentage->setPosition({0, -18});

    container->addChild(title);
    container->addChild(label);
    container->addChild(percentage);

    return container;
}

}


#include "GameplayTweaker.hpp"

#include <algorithm>

namespace GameplayTweaker {

static std::vector<ObjectChange> lastChanges;

std::vector<ObjectChange> createPreview(
    const std::vector<GameObject*>& objects,
    float spacingScale
) {
    std::vector<ObjectChange> changes;

    if (objects.empty())
        return changes;

    // Keep the modifier within a controlled range.
    spacingScale = std::clamp(spacingScale, 0.5f, 1.5f);

    float centerX = 0.f;
    size_t count = 0;

    for (auto object : objects) {
        if (!object)
            continue;

        centerX += object->getPositionX();
        count++;
    }

    if (count == 0)
        return changes;

    centerX /= static_cast<float>(count);

    for (auto object : objects) {
        if (!object)
            continue;

        CCPoint original = object->getPosition();

        float newX =
            centerX + (original.x - centerX) * spacingScale;

        CCPoint preview(newX, original.y);

        changes.push_back({
            object,
            original,
            preview
        });
    }

    return changes;
}

bool applyChanges(
    const std::vector<ObjectChange>& changes
) {
    if (changes.empty())
        return false;

    lastChanges = changes;

    for (const auto& change : changes) {
        if (!change.object)
            continue;

        change.object->setPosition(
            change.previewPosition
        );
    }

    return true;
}

bool undoLastChange() {
    if (lastChanges.empty())
        return false;

    for (const auto& change : lastChanges) {
        if (!change.object)
            continue;

        change.object->setPosition(
            change.originalPosition
        );
    }

    lastChanges.clear();
    return true;
}

}

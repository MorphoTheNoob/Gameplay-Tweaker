
#pragma once

#include <Geode/Geode.hpp>
#include <vector>

using namespace geode::prelude;

namespace GameplayTweaker {

    struct ScanReport {
        size_t objectCount = 0;
        size_t spacingCount = 0;
        float averageSpacing = 0.f;
        float minimumSpacing = 0.f;
        float maximumSpacing = 0.f;
    };

    struct ObjectChange {
        GameObject* object;
        CCPoint originalPosition;
        CCPoint previewPosition;
    };

    std::vector<GameObject*> getSelectedObjects(EditorUI* editor);

    ScanReport scanObjects(
        const std::vector<GameObject*>& objects
    );

    std::vector<ObjectChange> createPreview(
        const std::vector<GameObject*>& objects,
        float spacingScale
    );

    bool applyChanges(
        const std::vector<ObjectChange>& changes
    );

    bool undoLastChange();

}

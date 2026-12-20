
#include "GameplayTweaker.hpp"

#include <algorithm>
#include <cmath>

namespace GameplayTweaker {

std::vector<GameObject*> getSelectedObjects(EditorUI* editor) {
    std::vector<GameObject*> result;

    if (!editor)
        return result;

    auto selected = editor->getSelectedObjects();

    if (!selected)
        return result;

    for (unsigned int i = 0; i < selected->count(); i++) {
        auto object = static_cast<GameObject*>(
            selected->objectAtIndex(i)
        );

        if (object)
            result.push_back(object);
    }

    return result;
}

ScanReport scanObjects(
    const std::vector<GameObject*>& objects
) {
    ScanReport report;
    std::vector<float> positions;

    for (auto object : objects) {
        if (object) {
            positions.push_back(
                object->getPositionX()
            );
        }
    }

    report.objectCount = positions.size();

    if (positions.size() < 2)
        return report;

    std::sort(positions.begin(), positions.end());

    float total = 0.f;
    float minimum = INFINITY;
    float maximum = 0.f;

    for (size_t i = 1; i < positions.size(); i++) {
        float spacing = positions[i] - positions[i - 1];

        total += spacing;
        minimum = std::min(minimum, spacing);
        maximum = std::max(maximum, spacing);
    }

    report.spacingCount = positions.size() - 1;
    report.averageSpacing = total / report.spacingCount;
    report.minimumSpacing = minimum;
    report.maximumSpacing = maximum;

    return report;
}

}

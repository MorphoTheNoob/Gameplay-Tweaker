
#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace GameplayTweaker {

    enum class ModificationType {
        Buffed,
        Nerfed
    };

    class Watermark {
    public:
        static CCNode* create(
            ModificationType type,
            float strength
        );
    };

}

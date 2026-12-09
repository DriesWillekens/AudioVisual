#include "effects/BarsEffect.h"

#include <algorithm>

namespace wavelab {

    namespace {
        constexpr float kGap = 0.2f;  // deel van de balkbreedte dat leeg blijft
    }

    QString BarsEffect::name() const
    {
        return "Bars";
    }

    void BarsEffect::buildGeometry(const QList<float> &bands)
    {
        const Color bottom{0.10f, 0.20f, 0.55f};  // donkerblauw
        const Color low{0.10f, 0.75f, 0.85f};     // cyaan
        const Color high{0.95f, 0.25f, 0.60f};    // magenta

        const int count = static_cast<int>(bands.size());
        if (count == 0)
            return;

        // OpenGL-coördinaten lopen van -1 tot 1 in beide richtingen
        const float slot = 2.0f / static_cast<float>(count);
        const float barWidth = slot * (1.0f - kGap);

        for (int i = 0; i < count; ++i) {
            const float value = std::clamp(bands[i], 0.0f, 1.0f);
            const float x0 = -1.0f + i * slot + (slot - barWidth) / 2.0f;
            const float y1 = -1.0f + 2.0f * std::max(value, 0.01f) * 0.95f;
            addQuad(x0, -1.0f, x0 + barWidth, y1, bottom, mix(low, high, value));
        }
    }

}

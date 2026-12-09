#include "effects/RadialEffect.h"

#include <algorithm>
#include <cmath>

namespace wavelab {

    namespace {
        constexpr float kInnerRadius = 0.30f;  // waar de spaken beginnen
        constexpr float kMaxLength = 0.60f;    // maximale lengte van een spaak
        constexpr float kSpokeFill = 0.7f;     // deel van de hoek dat een spaak vult
        constexpr int kDiscSegments = 64;      // fijnheid van de middelste schijf
        constexpr int kBassBands = 4;          // laagste banden die de schijf aansturen
    }

    QString RadialEffect::name() const
    {
        return "Radial";
    }

    void RadialEffect::addPoint(float x, float y, Color c)
    {
        // Breed venster: x samendrukken; hoog venster: y samendrukken
        const float a = aspect();
        if (a >= 1.0f)
            addVertex(x / a, y, c);
        else
            addVertex(x, y * a, c);
    }

    void RadialEffect::buildGeometry(const QList<float> &bands)
    {
        const int count = static_cast<int>(bands.size());
        if (count == 0)
            return;

        const float pi = std::acos(-1.0f);
        const Color inner{0.10f, 0.20f, 0.55f};
        const Color low{0.10f, 0.75f, 0.85f};
        const Color high{0.95f, 0.25f, 0.60f};

        // 1. Middelste schijf, straal volgt de gemiddelde bas
        float bass = 0.0f;
        const int bassCount = std::min(kBassBands, count);
        for (int i = 0; i < bassCount; ++i)
            bass += bands[i];
        bass /= static_cast<float>(bassCount);

        const float discRadius = kInnerRadius * (0.55f + 0.35f * bass);
        const Color discCenter = mix(inner, low, bass);
        const Color discEdge = mix(inner, high, bass * 0.6f);
        for (int s = 0; s < kDiscSegments; ++s) {
            const float a0 = 2.0f * pi * s / kDiscSegments;
            const float a1 = 2.0f * pi * (s + 1) / kDiscSegments;
            addPoint(0.0f, 0.0f, discCenter);
            addPoint(discRadius * std::cos(a0), discRadius * std::sin(a0), discEdge);
            addPoint(discRadius * std::cos(a1), discRadius * std::sin(a1), discEdge);
        }

        // 2. Spaken: 2 * count, rechterhelft = lage -> hoge tonen van boven naar onder,
        //    linkerhelft is het spiegelbeeld
        const int spokes = 2 * count;
        const float step = 2.0f * pi / static_cast<float>(spokes);
        const float halfWidth = std::tan(step * kSpokeFill / 2.0f);  // relatief t.o.v. straal

        for (int k = 0; k < spokes; ++k) {
            const int band = k < count ? k : spokes - 1 - k;
            const float value = std::clamp(bands[band], 0.0f, 1.0f);
            const float r0 = kInnerRadius;
            const float r1 = kInnerRadius + kMaxLength * std::max(value, 0.02f);

            // Start bovenaan en draai met de klok mee
            const float angle = pi / 2.0f - (k + 0.5f) * step;
            const float dx = std::cos(angle), dy = std::sin(angle);  // richting naar buiten
            const float px = -dy, py = dx;                           // loodrecht daarop

            const float w0 = r0 * halfWidth, w1 = r1 * halfWidth;
            const Color top = mix(low, high, value);

            const float ax = r0 * dx - w0 * px, ay = r0 * dy - w0 * py;  // binnen links
            const float bx = r0 * dx + w0 * px, by = r0 * dy + w0 * py;  // binnen rechts
            const float cx = r1 * dx + w1 * px, cy = r1 * dy + w1 * py;  // buiten rechts
            const float ex = r1 * dx - w1 * px, ey = r1 * dy - w1 * py;  // buiten links

            addPoint(ax, ay, inner); addPoint(bx, by, inner); addPoint(cx, cy, top);
            addPoint(ax, ay, inner); addPoint(cx, cy, top);   addPoint(ex, ey, top);
        }
    }

}

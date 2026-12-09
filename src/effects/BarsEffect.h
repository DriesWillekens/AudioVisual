#pragma once
#include "effects/GeometryEffect.h"

namespace wavelab {

    // Klassieke spectrumbalken: één balk per frequentieband,
    // met een kleurverloop dat meekleurt met de hoogte.
    // Vereiste 4: 4.useful and correct inheritance (explain why)
    // BarsEffect "is een" GeometryEffect en erft daarvan de volledige OpenGL-code: shaders compileren,
    // VBO/VAO aanmaken, de vertices uploaden en tekenen. BarsEffect zelf bevat alleen buildGeometry(),
    // dat per band een rechthoek toevoegt. RadialEffect erft op dezelfde manier, zodat die
    // OpenGL-code maar één keer bestaan in plaats van gekopieerd te worden in elk effect.
    class BarsEffect : public GeometryEffect
    {
    public:
        QString name() const override;

    protected:
        void buildGeometry(const QList<float> &bands) override;
    };

}

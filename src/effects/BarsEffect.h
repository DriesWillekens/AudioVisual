#pragma once
#include "effects/GeometryEffect.h"

namespace wavelab {

    // Klassieke spectrumbalken: één balk per frequentieband,
    // met een kleurverloop dat meekleurt met de hoogte.
    class BarsEffect : public GeometryEffect
    {
    public:
        QString name() const override;

    protected:
        void buildGeometry(const QList<float> &bands) override;
    };

}

#pragma once
#include "effects/GeometryEffect.h"

namespace wavelab {

    // Cirkelvormig spectrum: spaken rond een cirkel (links/rechts gespiegeld)
    // en een middelste schijf die meepulseert met de bas.
    class RadialEffect : public GeometryEffect
    {
    public:
        QString name() const override;

    protected:
        void buildGeometry(const QList<float> &bands) override;

    private:
        // Zet een punt in een vierkante ruimte om naar het scherm, zodat cirkels rond blijven
        void addPoint(float x, float y, const Color &color);
    };

}

#pragma once
#include <QList>
#include <QString>

namespace wavelab {

    // Abstracte basisklasse voor alle visualisaties.
    // initialize(), resize() en render() worden altijd aangeroepen met een actieve OpenGL-context.
    // Vereiste 8: 8.useful and correct abstract base class
    // Effect heeft pure virtuele functies (name() en render()) en kan dus niet zelf aangemaakt worden:
    // een "effect zonder tekening" bestaat niet. Effect legt het contract vast dat elk effect moet
    // volgen, zodat VisualizerWidget (unique_ptr<Effect>) en EffectFactory met elk effect werken.
    class Effect
    {
    public:
        virtual ~Effect() = default;
        virtual QString name() const = 0;
        // Vereiste 9: 9.useful and correct virtual function
        // initialize() en resize() zijn virtueel met een lege standaardversie: een effect dat geen
        // OpenGL-resources of vensterafmetingen nodig heeft, moet ze niet overschrijven.
        // GeometryEffect overschrijft ze wel om shaders aan te maken en de beeldverhouding te
        // bewaren. VisualizerWidget roept ze aan via een Effect-pointer en krijgt zo de juiste versie.
        virtual void initialize() {}
        virtual void resize(int width, int height) { (void)width; (void)height; }
        virtual void render(const QList<float> &bands) = 0;
    };
}

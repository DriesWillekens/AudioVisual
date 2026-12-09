#pragma once
#include <QList>
#include <QString>

namespace wavelab {

    // Abstracte basisklasse voor alle visualisaties.
    // initialize(), resize() en render() worden altijd aangeroepen met een actieve OpenGL-context.
    class Effect
    {
    public:
        virtual ~Effect() = default;
        virtual QString name() const = 0;
        virtual void initialize() {}
        virtual void resize(int width, int height) { (void)width; (void)height; }
        virtual void render(const QList<float> &bands) = 0;
    };
}

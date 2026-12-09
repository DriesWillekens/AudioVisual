#pragma once
#include "effects/Effect.h"

#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <vector>

namespace wavelab {

    // Abstracte tussenklasse voor effecten die uit gekleurde driehoeken bestaan.
    // Regelt shaders, VBO en VAO; subklassen beschrijven enkel hun geometrie
    // in buildGeometry() (Template Method-pattern).
    // Vereiste 7: 7.useful and correct base class
    // GeometryEffect is de basisklasse van BarsEffect en RadialEffect en bevat hun gedeelde
    // implementatie: initialize() (shaders + VBO/VAO), resize() (beeldverhouding bijhouden),
    // render() (vertices uploaden en tekenen) en de hulpfuncties addVertex(), addQuad() en mix().
    // De OpenGL-resources zijn private, zodat subklassen ze niet verkeerd kunnen gebruiken; ze
    // krijgen enkel de protected hulpfuncties om hun geometrie op te bouwen.
    class GeometryEffect : public Effect
    {
    public:
        void initialize() override;
        void resize(int width, int height) override;
        void render(const QList<float> &bands) override;

    protected:
        struct Color { float r, g, b; };

        virtual void buildGeometry(const QList<float> &bands) = 0;

        // Hulpfuncties voor subklassen (coördinaten in OpenGL-ruimte, -1..1)
        void addVertex(float x, float y, Color c);
        void addQuad(float x0, float y0, float x1, float y1, Color bottom, Color top);
        static Color mix(Color a, Color b, float t);

        float aspect() const { return m_aspect; }  // breedte / hoogte

    private:
        QOpenGLShaderProgram m_program;
        QOpenGLBuffer m_vbo{QOpenGLBuffer::VertexBuffer};
        QOpenGLVertexArrayObject m_vao;
        std::vector<float> m_vertices;  // per vertex: x, y, r, g, b
        float m_aspect = 1.0f;
        bool m_ready = false;
    };

}

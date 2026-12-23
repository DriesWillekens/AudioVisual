#pragma once
#include "effects/Color.h"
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
    // render() (vertices uploaden en tekenen) en de hulpfuncties addVertex() en addQuad().
    // De OpenGL-resources zijn private, zodat subklassen ze niet verkeerd kunnen gebruiken; ze
    // krijgen enkel de protected hulpfuncties om hun geometrie op te bouwen.
    class GeometryEffect : public Effect
    {
    public:
        void initialize() override;
        void resize(int width, int height) override;
        void render(const QList<float> &bands) override;

    protected:
        // Het kleurenschema dat alle effecten delen
        struct Palette
        {
            Color base;  // onderkant van een balk of spaak
            Color low;   // top bij een stille band
            Color high;  // top bij een luide band
        };
        static const Palette &palette();

        virtual void buildGeometry(const QList<float> &bands) = 0;

        // Hulpfuncties voor subklassen (coördinaten in OpenGL-ruimte, -1..1)
        void addVertex(float x, float y, const Color &color);
        void addQuad(float x0, float y0, float x1, float y1, const Color &bottom, const Color &top);

        float aspect() const { return m_aspect; }  // breedte / hoogte

    private:
        // Precies zoals de GPU een hoekpunt uit de buffer leest
        struct Vertex
        {
            float x;
            float y;
            Color color;
        };

        QOpenGLShaderProgram m_program;
        QOpenGLBuffer m_vbo{QOpenGLBuffer::VertexBuffer};
        QOpenGLVertexArrayObject m_vao;
        std::vector<Vertex> m_vertices;
        float m_aspect = 1.0f;
        bool m_ready = false;
    };

}

#pragma once
#include "effects/Effect.h"

#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <vector>

namespace wavelab {

    // Klassieke spectrumbalken: één balk per frequentieband,
    // met een kleurverloop dat meekleurt met de hoogte.
    class BarsEffect : public Effect
    {
    public:
        QString name() const override;
        void initialize() override;
        void render(const QList<float> &bands) override;

    private:
        void buildVertices(const QList<float> &bands);

        QOpenGLShaderProgram m_program;
        QOpenGLBuffer m_vbo{QOpenGLBuffer::VertexBuffer};
        QOpenGLVertexArrayObject m_vao;
        std::vector<float> m_vertices;  // per vertex: x, y, r, g, b
        bool m_ready = false;
    };

}

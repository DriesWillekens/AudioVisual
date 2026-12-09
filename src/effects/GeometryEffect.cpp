#include "effects/GeometryEffect.h"

#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QDebug>

namespace wavelab {

    namespace {
        constexpr int kFloatsPerVertex = 5;   // x, y, r, g, b

        const char *kVertexShader = R"(
            #version 330 core
            layout(location = 0) in vec2 aPos;
            layout(location = 1) in vec3 aColor;
            out vec3 vColor;
            void main() {
                vColor = aColor;
                gl_Position = vec4(aPos, 0.0, 1.0);
            }
        )";

        const char *kFragmentShader = R"(
            #version 330 core
            in vec3 vColor;
            out vec4 fragColor;
            void main() {
                fragColor = vec4(vColor, 1.0);
            }
        )";
    }

    void GeometryEffect::initialize()
    {
        if (!m_program.addShaderFromSourceCode(QOpenGLShader::Vertex, kVertexShader)
            || !m_program.addShaderFromSourceCode(QOpenGLShader::Fragment, kFragmentShader)
            || !m_program.link()) {
            qWarning() << name() << ": shader fout:" << m_program.log();
            return;
        }

        m_vao.create();
        m_vao.bind();

        m_vbo.create();
        m_vbo.bind();
        m_vbo.setUsagePattern(QOpenGLBuffer::DynamicDraw);

        m_program.bind();
        m_program.enableAttributeArray(0);
        m_program.setAttributeBuffer(0, GL_FLOAT, 0, 2, kFloatsPerVertex * sizeof(float));
        m_program.enableAttributeArray(1);
        m_program.setAttributeBuffer(1, GL_FLOAT, 2 * sizeof(float), 3,
                                     kFloatsPerVertex * sizeof(float));
        m_program.release();

        m_vao.release();
        m_vbo.release();
        m_ready = true;
    }

    void GeometryEffect::resize(int width, int height)
    {
        if (width > 0 && height > 0)
            m_aspect = static_cast<float>(width) / static_cast<float>(height);
    }

    void GeometryEffect::render(const QList<float> &bands)
    {
        if (!m_ready)
            return;

        m_vertices.clear();
        buildGeometry(bands);
        if (m_vertices.empty())
            return;

        m_vbo.bind();
        m_vbo.allocate(m_vertices.data(), static_cast<int>(m_vertices.size() * sizeof(float)));
        m_vbo.release();

        m_program.bind();
        m_vao.bind();
        QOpenGLContext::currentContext()->functions()->glDrawArrays(
            GL_TRIANGLES, 0, static_cast<GLsizei>(m_vertices.size() / kFloatsPerVertex));
        m_vao.release();
        m_program.release();
    }

    void GeometryEffect::addVertex(float x, float y, Color c)
    {
        m_vertices.insert(m_vertices.end(), {x, y, c.r, c.g, c.b});
    }

    void GeometryEffect::addQuad(float x0, float y0, float x1, float y1, Color bottom, Color top)
    {
        addVertex(x0, y0, bottom); addVertex(x1, y0, bottom); addVertex(x1, y1, top);
        addVertex(x0, y0, bottom); addVertex(x1, y1, top);    addVertex(x0, y1, top);
    }

    GeometryEffect::Color GeometryEffect::mix(Color a, Color b, float t)
    {
        return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t};
    }

}

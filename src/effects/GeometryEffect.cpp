#include "effects/GeometryEffect.h"

#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QDebug>
#include <cstddef>

namespace wavelab {

    namespace {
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
        m_program.setAttributeBuffer(0, GL_FLOAT, offsetof(Vertex, x), 2, sizeof(Vertex));
        m_program.enableAttributeArray(1);
        // Qt normaliseert gehele getallen: 0..255 komt in de shader aan als 0.0..1.0
        static_assert(sizeof(Color) == 3 && sizeof(Vertex) == 12, "onverwachte geheugenindeling");
        m_program.setAttributeBuffer(1, GL_UNSIGNED_BYTE, offsetof(Vertex, color), 3, sizeof(Vertex));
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
        m_vbo.allocate(m_vertices.data(), static_cast<int>(m_vertices.size() * sizeof(Vertex)));
        m_vbo.release();

        m_program.bind();
        m_vao.bind();
        QOpenGLContext::currentContext()->functions()->glDrawArrays(
            GL_TRIANGLES, 0, static_cast<GLsizei>(m_vertices.size()));
        m_vao.release();
        m_program.release();
    }

    const GeometryEffect::Palette &GeometryEffect::palette()
    {
        static const Palette palette{Color(0x1A338C),   // donkerblauw
                                     Color(0x1ABFD9),   // cyaan
                                     Color(0xF24099)};  // magenta
        return palette;
    }

    void GeometryEffect::addVertex(float x, float y, const Color &color)
    {
        m_vertices.push_back({x, y, color});
    }

    void GeometryEffect::addQuad(float x0, float y0, float x1, float y1,
                                 const Color &bottom, const Color &top)
    {
        addVertex(x0, y0, bottom); addVertex(x1, y0, bottom); addVertex(x1, y1, top);
        addVertex(x0, y0, bottom); addVertex(x1, y1, top);    addVertex(x0, y1, top);
    }

}

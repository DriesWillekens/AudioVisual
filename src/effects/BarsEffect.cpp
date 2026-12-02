#include "effects/BarsEffect.h"

#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QDebug>
#include <algorithm>

namespace wavelab {

    namespace {
        constexpr int kFloatsPerVertex = 5;   // x, y, r, g, b
        constexpr int kVerticesPerBar = 6;    // twee driehoeken
        constexpr float kGap = 0.2f;          // deel van de balkbreedte dat leeg blijft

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

        // Lineaire interpolatie tussen twee kleuren
        void mix(const float a[3], const float b[3], float t, float out[3])
        {
            for (int i = 0; i < 3; ++i)
                out[i] = a[i] + (b[i] - a[i]) * t;
        }
    }

    QString BarsEffect::name() const
    {
        return "Bars";
    }

    void BarsEffect::initialize()
    {
        if (!m_program.addShaderFromSourceCode(QOpenGLShader::Vertex, kVertexShader)
            || !m_program.addShaderFromSourceCode(QOpenGLShader::Fragment, kFragmentShader)
            || !m_program.link()) {
            qWarning() << "BarsEffect: shader fout:" << m_program.log();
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

    void BarsEffect::buildVertices(const QList<float> &bands)
    {
        static const float bottom[3] = {0.10f, 0.20f, 0.55f};  // donkerblauw
        static const float low[3]    = {0.10f, 0.75f, 0.85f};  // cyaan
        static const float high[3]   = {0.95f, 0.25f, 0.60f};  // magenta

        m_vertices.clear();
        const int count = static_cast<int>(bands.size());
        if (count == 0)
            return;
        m_vertices.reserve(static_cast<std::size_t>(count * kVerticesPerBar * kFloatsPerVertex));

        // OpenGL-coördinaten lopen van -1 tot 1 in beide richtingen
        const float slot = 2.0f / static_cast<float>(count);
        const float barWidth = slot * (1.0f - kGap);

        for (int i = 0; i < count; ++i) {
            const float value = std::clamp(bands[i], 0.0f, 1.0f);
            const float x0 = -1.0f + i * slot + (slot - barWidth) / 2.0f;
            const float x1 = x0 + barWidth;
            const float y0 = -1.0f;
            const float y1 = -1.0f + 2.0f * std::max(value, 0.01f) * 0.95f;

            float top[3];
            mix(low, high, value, top);

            auto push = [this](float x, float y, const float c[3]) {
                m_vertices.insert(m_vertices.end(), {x, y, c[0], c[1], c[2]});
            };
            push(x0, y0, bottom); push(x1, y0, bottom); push(x1, y1, top);
            push(x0, y0, bottom); push(x1, y1, top);    push(x0, y1, top);
        }
    }

    void BarsEffect::render(const QList<float> &bands)
    {
        if (!m_ready)
            return;

        buildVertices(bands);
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

}

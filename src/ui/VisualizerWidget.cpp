#include "ui/VisualizerWidget.h"

namespace wavelab {

    VisualizerWidget::VisualizerWidget(QWidget *parent)
        : QOpenGLWidget(parent)
    {
    }

    VisualizerWidget::~VisualizerWidget()
    {
        // OpenGL-resources van het effect moeten opgeruimd worden terwijl de context actief is
        makeCurrent();
        m_effect.reset();
        doneCurrent();
    }

    void VisualizerWidget::setEffect(std::unique_ptr<Effect> effect)
    {
        makeCurrent();
        m_effect = std::move(effect);
        // Bestaat de context al, initialiseer dan meteen; anders gebeurt dat in initializeGL()
        if (m_glReady && m_effect) {
            m_effect->initialize();
            m_effect->resize(width(), height());
        }
        doneCurrent();
        update();
    }

    void VisualizerWidget::setBands(const QList<float> &bands)
    {
        m_bands = bands;
        update();
    }

    void VisualizerWidget::initializeGL()
    {
        initializeOpenGLFunctions();
        glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
        m_glReady = true;
        if (m_effect)
            m_effect->initialize();
    }

    void VisualizerWidget::resizeGL(int w, int h)
    {
        glViewport(0, 0, w, h);
        if (m_effect)
            m_effect->resize(w, h);
    }

    void VisualizerWidget::paintGL()
    {
        glClear(GL_COLOR_BUFFER_BIT);
        if (m_effect)
            m_effect->render(m_bands);
    }
}

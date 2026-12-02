#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QList>
#include <memory>
#include "effects/Effect.h"

namespace wavelab {

    class VisualizerWidget : public QOpenGLWidget, protected QOpenGLFunctions
    {
        Q_OBJECT
    public:
        explicit VisualizerWidget(QWidget *parent = nullptr);
        ~VisualizerWidget() override;
        void setEffect(std::unique_ptr<Effect> effect);

    public slots:
        void setBands(const QList<float> &bands);

    protected:
        void initializeGL() override;
        void resizeGL(int w, int h) override;
        void paintGL() override;

    private:
        std::unique_ptr<Effect> m_effect;
        QList<float> m_bands;
        bool m_glReady = false;
    };

}

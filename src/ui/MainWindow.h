#pragma once
#include <QMainWindow>
#include <QList>
#include "effects/EffectFactory.h"

class QComboBox;
class QProgressBar;
class QPushButton;

namespace wavelab {

    class VisualizerWidget;
    class AudioCapture;
    class SpectrumAnalyzer;

    class MainWindow : public QMainWindow
    {
        Q_OBJECT
    public:
        explicit MainWindow(QWidget *parent = nullptr);

    private slots:
        void toggleCapture();
        void onSamples(const QList<float> &samples);
        void onCaptureError(const QString &message);
        void onEffectChanged(const QString &name);

    private:
        VisualizerWidget *m_visualizer;
        AudioCapture *m_capture;
        SpectrumAnalyzer *m_analyzer;
        QProgressBar *m_levelBar;
        QPushButton *m_toggleButton;
        QComboBox *m_effectBox;
        EffectFactory m_effects;
        float m_level = 0.0f;
    };

}
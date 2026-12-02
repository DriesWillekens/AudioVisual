#pragma once
#include <QMainWindow>
#include <QList>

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

    private:
        VisualizerWidget *m_visualizer;
        AudioCapture *m_capture;
        SpectrumAnalyzer *m_analyzer;
        QProgressBar *m_levelBar;
        QPushButton *m_toggleButton;
        float m_level = 0.0f;
    };

}
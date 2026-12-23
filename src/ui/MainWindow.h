#pragma once
#include <QMainWindow>
#include <QList>
#include <QThread>
#include "effects/EffectFactory.h"
#include "settings/AppSettings.h"

class QCloseEvent;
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
        ~MainWindow() override;

    protected:
        void closeEvent(QCloseEvent *event) override;

    private slots:
        void toggleCapture();
        void onSamples(const QList<float> &samples);
        void onCaptureError(const QString &message);
        void onEffectChanged(const QString &name);

    private:
        void loadSettings();
        void saveSettings();

        // Vereiste 6: 6.useful and correct object composition (explain why)
        // MainWindow is opgebouwd uit de onderdelen van de app: een audiobron (m_capture), de
        // FFT-analyse (m_analyzer), het OpenGL-scherm (m_visualizer) en de effectfabriek (m_effects).
        // MainWindow maakt ze aan in zijn constructor en bezit ze: m_visualizer en m_capture krijgen
        // 'this' als parent en worden door Qt verwijderd, m_analyzer draait in een eigen thread en
        // wordt in de destructor van MainWindow verwijderd, m_effects is een gewone member.
        // Elk onderdeel doet één taak; MainWindow verbindt ze enkel met signals/slots.
        VisualizerWidget *m_visualizer;
        AudioCapture *m_capture;
        SpectrumAnalyzer *m_analyzer;
        QProgressBar *m_levelBar;
        QPushButton *m_toggleButton;
        QComboBox *m_effectBox;
        EffectFactory m_effects;
        AppSettings m_settings;
        QThread m_analysisThread;
        float m_level = 0.0f;
    };

}
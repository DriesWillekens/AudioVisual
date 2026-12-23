#include "ui/MainWindow.h"
#include "ui/VisualizerWidget.h"
#include "audio/LoopbackCapture.h"
#include "dsp/SpectrumAnalyzer.h"

#include <QCloseEvent>
#include <QComboBox>
#include <QDebug>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QStandardPaths>
#include <QStatusBar>
#include <QVBoxLayout>
#include <algorithm>
#include <cmath>
#include <exception>
#include <filesystem>
#include <memory>
#include <string>

namespace wavelab {

    namespace {
        // Per gebruiker, bv. C:/Users/<naam>/AppData/Local/AudioVisual/settings.ini
        std::filesystem::path settingsFile()
        {
            const QString folder = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
            return std::filesystem::path(folder.toStdWString()) / "settings.ini";
        }
    }

    MainWindow::MainWindow(QWidget *parent)
        : QMainWindow(parent), m_visualizer(new VisualizerWidget(this)),
          m_capture(new LoopbackCapture(this)), m_analyzer(new SpectrumAnalyzer(2048, 32)),
          m_levelBar(new QProgressBar(this)),
          m_toggleButton(new QPushButton("Start capture", this)),
          m_effectBox(new QComboBox(this))
    {
        setWindowTitle("WaveLab");
        setMinimumSize(300, 300);

        m_effectBox->addItems(m_effects.names());
        loadSettings();
        onEffectChanged(m_effectBox->currentText());

        m_levelBar->setRange(0,100);
        m_levelBar->setTextVisible(false);

        auto *central = new QWidget(this);
        auto *layout = new QVBoxLayout(central);
        layout->addWidget(m_visualizer, 1);
        layout->addWidget(m_levelBar);
        auto *controls = new QHBoxLayout;
        controls->addWidget(new QLabel("Effect:", this));
        controls->addWidget(m_effectBox);
        controls->addStretch(1);
        controls->addWidget(m_toggleButton);
        layout->addLayout(controls);
        setCentralWidget(central);

        connect(m_toggleButton, &QPushButton::clicked, this, &MainWindow::toggleCapture);
        connect(m_effectBox, &QComboBox::currentTextChanged, this, &MainWindow::onEffectChanged);
        connect(m_capture, &AudioCapture::samplesReady, this, &MainWindow::onSamples);
        connect(m_capture, &AudioCapture::errorOccurred, this, &MainWindow::onCaptureError);
        connect(m_capture, &AudioCapture::samplesReady, m_analyzer, &SpectrumAnalyzer::addSamples);
        connect(m_analyzer, &SpectrumAnalyzer::bandsReady, m_visualizer, &VisualizerWidget::setBands);

        // Vereiste 50: 50.useful usage of threads
        // De FFT-analyse draait in een eigen thread, zodat het rekenwerk (~94 FFT's per seconde) de
        // GUI-thread niet belast en de knoppen en de animatie vlot blijven. Omdat m_analyzer in
        // m_analysisThread leeft, zet Qt samplesReady en bandsReady automatisch in de wachtrij van de
        // ontvangende thread. Beide threads raken zo nooit tegelijk dezelfde data aan (geen mutex nodig).
        m_analyzer->moveToThread(&m_analysisThread);
        m_analysisThread.start();
    }

    MainWindow::~MainWindow()
    {
        m_capture->stop();  // eerst de bron stoppen, dan pas de verwerking
        m_analysisThread.quit();
        m_analysisThread.wait();

        // Vereiste 42: 42.dynamic memory removing (delete or kill children)
        // m_analyzer heeft geen parent, want een QObject met een parent kan niet naar een andere
        // thread verhuizen. Qt ruimt het dus niet op en dat moet hier met delete. Dat is pas veilig
        // na wait(): dan is de thread gestopt en gebruikt niemand het object nog.
        delete m_analyzer;
    }

    void MainWindow::closeEvent(QCloseEvent *event)
    {
        saveSettings();
        QMainWindow::closeEvent(event);
    }

    void MainWindow::loadSettings()
    {
        // Vereiste 48: 48.useful exception handling
        // AppSettings::load() gooit een exception als het bestand beschadigd is (bv. "width=breed").
        // Zonder catch zou WaveLab dan niet meer opstarten. Hier vangen we de fout op, houden we de
        // standaardwaarden van m_settings en krijgt de gebruiker een melding in de statusbalk.
        try {
            m_settings = AppSettings::load(settingsFile());
        } catch (const std::exception &error) {
            qWarning() << error.what();
            statusBar()->showMessage("Instellingen niet geladen, standaardwaarden gebruikt.", 10000);
        }
        resize(m_settings.windowWidth(), m_settings.windowHeight());
        // Bestaat het bewaarde effect niet meer, dan blijft het eerste effect geselecteerd
        // Vereiste 38: 38.at least 4 useful const references for variables
        // effectName is een andere naam voor de string in m_settings: geen kopie, en per ongeluk
        // wijzigen kan niet. De andere: 'colors' in BarsEffect.cpp en RadialEffect.cpp (het gedeelde
        // kleurenschema), 'creator' in EffectFactory.cpp (kopieert geen std::function) en 'error' in de
        // catch-blokken van dit bestand (een kopie zou het echte type van de exception verliezen).
        const std::string &effectName = m_settings.effectName();
        const int index = m_effectBox->findText(QString::fromStdString(effectName));
        if (index >= 0)
            m_effectBox->setCurrentIndex(index);
    }

    void MainWindow::saveSettings()
    {
        try {
            const QSize size = isMaximized() ? normalGeometry().size() : this->size();
            // Eerst op een kopie: gaat er iets mis, dan blijft m_settings ongewijzigd
            AppSettings updated(m_settings);
            updated.setEffectName(m_effectBox->currentText().toStdString());
            updated.setWindowSize(size.width(), size.height());
            updated.save(settingsFile());
            m_settings = updated;
        } catch (const std::exception &error) {
            // Niet kunnen opslaan mag het afsluiten niet tegenhouden
            qWarning() << error.what();
        }
    }

    void MainWindow::toggleCapture(){

        if(m_capture->isRunning()){
            m_capture->stop();
            m_toggleButton->setText("Start capture");
            m_level = 0.0f;
            m_levelBar->setValue(0);
            // Via de wachtrij, want m_analyzer leeft in een andere thread
            QMetaObject::invokeMethod(m_analyzer, &SpectrumAnalyzer::reset);
        }
        else if (m_capture->start()) {
            const int rate = m_capture->sampleRate();
            QMetaObject::invokeMethod(m_analyzer, [analyzer = m_analyzer, rate] {
                analyzer->setSampleRate(rate);
            });
            m_toggleButton->setText("Stop capture");
        }
    }

    void MainWindow::onSamples(const QList<float> &samples){
        if (samples.isEmpty())
            return;

        // RMS-niveau omzetten naar dB en schalen van -60..0 dB naar 0..100
        double sum = 0.0;
        for (float s : samples)
            sum += static_cast<double>(s) * s;
        const double rms = std::sqrt(sum / samples.size());
        const double db = 20.0 * std::log10(std::max(rms, 1e-6));
        const float value = static_cast<float>(std::clamp((db + 60.0) / 60.0 * 100.0, 0.0, 100.0));

        // Snel omhoog, langzaam omlaag
        m_level = std::max(value, m_level * 0.92f);
        m_levelBar->setValue(static_cast<int>(m_level));
    }

    void MainWindow::onEffectChanged(const QString &name){
        if (auto effect = m_effects.create(name))
            m_visualizer->setEffect(std::move(effect));
    }

    void MainWindow::onCaptureError(const QString &message){
        QMessageBox::warning(this, "WaveLab", message);
    }

}
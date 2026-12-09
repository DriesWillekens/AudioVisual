#include "ui/MainWindow.h"
#include "ui/VisualizerWidget.h"
#include "audio/LoopbackCapture.h"
#include "dsp/SpectrumAnalyzer.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QVBoxLayout>
#include <algorithm>
#include <cmath>
#include <memory>

namespace wavelab {

    MainWindow::MainWindow(QWidget *parent)
        : QMainWindow(parent), m_visualizer(new VisualizerWidget(this)),
          m_capture(new LoopbackCapture(this)), m_analyzer(new SpectrumAnalyzer(2048, 32, this)),
          m_levelBar(new QProgressBar(this)),
          m_toggleButton(new QPushButton("Start capture", this)),
          m_effectBox(new QComboBox(this))
    {
        setWindowTitle("WaveLab");
        resize(1000, 600);

        m_effectBox->addItems(m_effects.names());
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
    }

    void MainWindow::toggleCapture(){

        if(m_capture->isRunning()){
            m_capture->stop();
            m_toggleButton->setText("Start capture");
            m_level = 0.0f;
            m_levelBar->setValue(0);
            m_analyzer->reset();
        }
        else if (m_capture->start()) {
            m_analyzer->setSampleRate(m_capture->sampleRate());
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
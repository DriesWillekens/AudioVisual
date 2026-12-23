#pragma once
#include <QObject>
#include <QList>
#include <QString>

namespace wavelab {

    // Vereiste 2: 2.useful and correct abstraction (explain why)
    // AudioCapture toont enkel WAT een audiobron doet: start(), stop(), isRunning(), sampleRate()
    // en de signal samplesReady(). HOE de samples binnenkomen (WASAPI-loopback via miniaudio,
    // ma_device, de audio-callback op een aparte thread) zit verborgen in LoopbackCapture.
    // MainWindow werkt daardoor met een AudioCapture* en hoeft niets van miniaudio te weten.
    // Voor een andere bron (microfoon, audiobestand) verandert in MainWindow enkel de regel die het
    // object aanmaakt (new LoopbackCapture); alle andere code blijft gelijk.
    class AudioCapture : public QObject
    {
        Q_OBJECT
    public:
        explicit AudioCapture(QObject *parent = nullptr);
        ~AudioCapture() override = default;

        virtual bool start() = 0;
        virtual void stop() = 0;
        virtual bool isRunning() const = 0;
        virtual int sampleRate() const = 0;

    signals:
        void samplesReady(const QList<float> &samples);
        void errorOccurred(const QString &message);
    };
}
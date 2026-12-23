#pragma once
#include <QObject>
#include <QList>
#include <vector>
#include "dsp/RingBuffer.h"

namespace wavelab {

    // Verzamelt mono samples, doet een FFT met Hann-venster en verdeelt het
    // spectrum in logaritmisch verdeelde banden (genormaliseerd 0..1).
    class SpectrumAnalyzer : public QObject
    {
        Q_OBJECT
    public:
        explicit SpectrumAnalyzer(int fftSize = 2048, int bandCount = 32,
                                  QObject *parent = nullptr);

        void setSampleRate(int sampleRate);
        int bandCount() const;
        void reset();

        // Pure berekening: één frame samples -> banden. Publiek zodat je het kunt testen.
        QList<float> computeBands(const std::vector<float> &frame) const;

    public slots:
        void addSamples(const QList<float> &samples);

    signals:
        void bandsReady(const QList<float> &bands);

    private:
        // Vereiste 3: 3.useful and correct encapsulation (explain why)
        // De ringbuffer met samples, het Hann-venster en de afgevlakte banden zijn private.
        // Van buitenaf kan je enkel samples toevoegen (addSamples), resetten of de sample rate zetten,
        // en setSampleRate() weigert waarden <= 0. Zo kan geen enkele andere klasse de grootte van
        // de buffer of het venster veranderen: ze blijven altijd even lang als de FFT.
        int m_fftSize;
        int m_bandCount;
        int m_sampleRate = 48000;
        int m_hopSize;
        int m_samplesSinceLast = 0;
        RingBuffer<float> m_buffer;    // de laatste fftSize samples
        std::vector<float> m_frame;    // m_buffer in chronologische volgorde, telkens hergebruikt
        std::vector<float> m_window;   // Hann-venster
        QList<float> m_smoothed;
    };

}

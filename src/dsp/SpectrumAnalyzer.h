#pragma once
#include <QObject>
#include <QList>
#include <cstddef>
#include <vector>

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
        int m_fftSize;
        int m_bandCount;
        int m_sampleRate = 48000;
        int m_hopSize;
        int m_samplesSinceLast = 0;
        std::vector<float> m_buffer;   // ringbuffer van fftSize samples
        std::size_t m_writePos = 0;
        std::vector<float> m_window;   // Hann-venster
        QList<float> m_smoothed;
    };

}

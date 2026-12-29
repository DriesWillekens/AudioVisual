#include "dsp/SpectrumAnalyzer.h"
#include "dsp/Fft.h"

#include <algorithm>
#include <cmath>
#include <complex>
#include <stdexcept>

namespace wavelab {

    namespace {
        constexpr float kMinFreq = 30.0f;     // Hz, onderkant van de eerste band
        constexpr float kMaxFreq = 16000.0f;  // Hz, bovenkant van de laatste band
        constexpr float kFloorDb = -70.0f;    // alles hieronder telt als 0
        constexpr float kDecay = 0.85f;       // valsnelheid van de balken
    }

    // Vereiste 25: 25.member initialization in constructors (the stuff behind a colon)
    // De members krijgen hun waarde achter de dubbelpunt, dus voor de body start. Voor m_buffer is
    // dat verplicht: RingBuffer heeft geen default constructor. Voor de vectors vermijdt het dat ze
    // eerst leeg aangemaakt en daarna opnieuw gevuld worden.
    SpectrumAnalyzer::SpectrumAnalyzer(int fftSize, int bandCount, QObject *parent)
        : QObject(parent), m_fftSize(fftSize), m_bandCount(bandCount),
          m_hopSize(fftSize / 4), m_buffer(static_cast<std::size_t>(fftSize)),
          m_window(static_cast<std::size_t>(fftSize)), m_smoothed(bandCount, 0.0f)
    {
        if (!Fft::isPowerOfTwo(static_cast<std::size_t>(fftSize)) || bandCount <= 0)
            throw std::invalid_argument("Ongeldige FFT-grootte of aantal banden");

        const double pi = std::acos(-1.0);
        for (int i = 0; i < fftSize; ++i)
            m_window[static_cast<std::size_t>(i)] =
                static_cast<float>(0.5 * (1.0 - std::cos(2.0 * pi * i / (fftSize - 1))));
    }

    void SpectrumAnalyzer::setSampleRate(int sampleRate)
    {
        if (sampleRate > 0)
            m_sampleRate = sampleRate;
    }

    int SpectrumAnalyzer::bandCount() const
    {
        return m_bandCount;
    }

    void SpectrumAnalyzer::reset()
    {
        m_buffer.clear();
        m_samplesSinceLast = 0;
        m_smoothed.fill(0.0f);
        emit bandsReady(m_smoothed);
    }

    void SpectrumAnalyzer::addSamples(const QList<float> &samples)
    {
        for (float s : samples)
            m_buffer.push(s);
        m_samplesSinceLast += static_cast<int>(samples.size());
        if (m_samplesSinceLast < m_hopSize)
            return;
        m_samplesSinceLast %= m_hopSize;  // keep the remainder so the hop stays 512 samples on average

        m_buffer.copyTo(m_frame);
        const QList<float> bands = computeBands(m_frame);

        // Snel omhoog, langzaam omlaag
        for (int i = 0; i < m_bandCount; ++i)
            m_smoothed[i] = std::max(bands[i], m_smoothed[i] * kDecay);

        emit bandsReady(m_smoothed);
    }

    QList<float> SpectrumAnalyzer::computeBands(const std::vector<float> &frame) const
    {
        const std::size_t n = static_cast<std::size_t>(m_fftSize);
        std::vector<std::complex<float>> data(n);
        for (std::size_t i = 0; i < n; ++i) {
            const float s = i < frame.size() ? frame[i] : 0.0f;
            data[i] = {s * m_window[i], 0.0f};
        }

        Fft::transform(data);

        // Normalisatie: een sinus met amplitude 1 geeft ongeveer 0 dB.
        // Enkelzijdig spectrum (x2) en Hann-venster heeft gemiddelde 0.5 (x2) -> 4 / n.
        const float norm = 4.0f / static_cast<float>(n);
        const float binHz = static_cast<float>(m_sampleRate) / static_cast<float>(n);
        const std::size_t maxBin = n / 2;
        const float maxFreq = std::min(kMaxFreq, m_sampleRate / 2.0f);

        QList<float> bands(m_bandCount, 0.0f);
        for (int b = 0; b < m_bandCount; ++b) {
            // Logaritmische bandgrenzen tussen kMinFreq en maxFreq
            const float f0 = kMinFreq * std::pow(maxFreq / kMinFreq,
                                                 static_cast<float>(b) / m_bandCount);
            const float f1 = kMinFreq * std::pow(maxFreq / kMinFreq,
                                                 static_cast<float>(b + 1) / m_bandCount);
            std::size_t lo = static_cast<std::size_t>(std::floor(f0 / binHz));
            std::size_t hi = static_cast<std::size_t>(std::ceil(f1 / binHz));
            lo = std::clamp<std::size_t>(lo, 1, maxBin - 1);
            hi = std::clamp<std::size_t>(hi, lo + 1, maxBin);

            // Piek binnen de band, zodat smalle lage banden niet leeg blijven
            float peak = 0.0f;
            for (std::size_t k = lo; k < hi; ++k)
                peak = std::max(peak, std::abs(data[k]) * norm);

            const float db = 20.0f * std::log10(std::max(peak, 1e-7f));
            bands[b] = std::clamp((db - kFloorDb) / -kFloorDb, 0.0f, 1.0f);
        }
        return bands;
    }

}

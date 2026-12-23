#include "dsp/Fft.h"
#include "dsp/SpectrumAnalyzer.h"

#include <QtTest>
#include <algorithm>
#include <cmath>
#include <complex>
#include <stdexcept>
#include <vector>

namespace wavelab {

    namespace {
        constexpr int kFftSize = 2048;
        constexpr int kBandCount = 32;
        constexpr int kSampleRate = 48000;
        const double kPi = std::acos(-1.0);

        std::vector<float> makeSine(double frequency)
        {
            std::vector<float> frame(kFftSize);
            for (int i = 0; i < kFftSize; ++i)
                frame[i] = static_cast<float>(std::sin(2.0 * kPi * frequency * i / kSampleRate));
            return frame;
        }

        // Midden (logaritmisch) van een band; de banden lopen van 30 Hz tot 16 kHz
        double bandCenter(int band)
        {
            return 30.0 * std::pow(16000.0 / 30.0, (band + 0.5) / kBandCount);
        }
    }

    // Vereiste 53: 53.test-driven development (= written test plan or unit tests)
    // Deze tests controleren de berekening achter de visualisatie zonder geluidskaart of venster:
    // een sinus met een gekende frequentie moet in de juiste band vallen, stilte moet nul geven en
    // een ongeldige FFT-grootte moet geweigerd worden. Een fout in de FFT, het Hann-venster of de
    // bandgrenzen valt zo meteen op; op het scherm zie je enkel "iets dat beweegt".
    class SpectrumAnalyzerTest : public QObject
    {
        Q_OBJECT
    private slots:
        void fftFindsSineBin();
        void fftRejectsInvalidLength();
        void sineLandsInCorrectBand_data();
        void sineLandsInCorrectBand();
        void silenceGivesZeroBands();
        void invalidFftSizeThrows();
        void addSamplesWaitsForFullHop();
        void bandsFallSlowlyAfterSound();
    };

    void SpectrumAnalyzerTest::fftFindsSineBin()
    {
        constexpr int size = 1024;
        std::vector<std::complex<float>> data(size);
        for (int i = 0; i < size; ++i)
            data[i] = {static_cast<float>(std::sin(2.0 * kPi * 50 * i / size)), 0.0f};

        Fft::transform(data);

        for (int bin = 0; bin <= size / 2; ++bin) {
            const float expected = bin == 50 ? size / 2.0f : 0.0f;
            QVERIFY2(std::abs(std::abs(data[bin]) - expected) < 0.1f,
                     qPrintable(QString("bin %1").arg(bin)));
        }
    }

    void SpectrumAnalyzerTest::fftRejectsInvalidLength()
    {
        std::vector<std::complex<float>> data(1000);
        QVERIFY_THROWS_EXCEPTION(std::invalid_argument, Fft::transform(data));
    }

    void SpectrumAnalyzerTest::sineLandsInCorrectBand_data()
    {
        QTest::addColumn<int>("band");
        QTest::newRow("laag") << 10;
        QTest::newRow("midden") << 20;
        QTest::newRow("hoog") << 28;
    }

    void SpectrumAnalyzerTest::sineLandsInCorrectBand()
    {
        QFETCH(int, band);
        SpectrumAnalyzer analyzer(kFftSize, kBandCount);
        analyzer.setSampleRate(kSampleRate);

        const QList<float> bands = analyzer.computeBands(makeSine(bandCenter(band)));

        QCOMPARE(bands.size(), kBandCount);
        const auto loudest = std::max_element(bands.cbegin(), bands.cend());
        QCOMPARE(static_cast<int>(loudest - bands.cbegin()), band);
        QVERIFY(*loudest > 0.95f);  // volle amplitude ligt dicht bij 0 dB
    }

    void SpectrumAnalyzerTest::silenceGivesZeroBands()
    {
        const SpectrumAnalyzer analyzer(kFftSize, kBandCount);
        const QList<float> bands = analyzer.computeBands(std::vector<float>(kFftSize, 0.0f));
        QCOMPARE(bands, QList<float>(kBandCount, 0.0f));
    }

    void SpectrumAnalyzerTest::invalidFftSizeThrows()
    {
        QVERIFY_THROWS_EXCEPTION(std::invalid_argument, SpectrumAnalyzer(1000, kBandCount));
        QVERIFY_THROWS_EXCEPTION(std::invalid_argument, SpectrumAnalyzer(kFftSize, 0));
    }

    void SpectrumAnalyzerTest::addSamplesWaitsForFullHop()
    {
        SpectrumAnalyzer analyzer(kFftSize, kBandCount);
        QSignalSpy spy(&analyzer, &SpectrumAnalyzer::bandsReady);

        analyzer.addSamples(QList<float>(kFftSize / 4 - 1, 0.0f));
        QCOMPARE(spy.count(), 0);
        analyzer.addSamples(QList<float>(1, 0.0f));
        QCOMPARE(spy.count(), 1);
    }

    void SpectrumAnalyzerTest::bandsFallSlowlyAfterSound()
    {
        SpectrumAnalyzer analyzer(kFftSize, kBandCount);
        analyzer.setSampleRate(kSampleRate);
        QList<float> last;
        connect(&analyzer, &SpectrumAnalyzer::bandsReady, this,
                [&last](const QList<float> &bands) { last = bands; });

        const std::vector<float> sine = makeSine(bandCenter(20));
        analyzer.addSamples(QList<float>(sine.cbegin(), sine.cend()));
        const float loud = last[20];

        analyzer.addSamples(QList<float>(kFftSize, 0.0f));
        QVERIFY(last[20] < loud);
        QVERIFY(last[20] > 0.0f);

        analyzer.reset();
        QCOMPARE(last, QList<float>(kBandCount, 0.0f));
    }

}

QTEST_GUILESS_MAIN(wavelab::SpectrumAnalyzerTest)
#include "SpectrumAnalyzerTest.moc"

#include "effects/Color.h"

#include <QtTest>

namespace wavelab {

    class ColorTest : public QObject
    {
        Q_OBJECT
    private slots:
        void hexIsSplitIntoChannels();
        void mixInterpolates();
        void mixClampsAmount();

    private:
        static void compare(const Color &color, int r, int g, int b);
    };

    void ColorTest::compare(const Color &color, int r, int g, int b)
    {
        QCOMPARE(int(color.red()), r);
        QCOMPARE(int(color.green()), g);
        QCOMPARE(int(color.blue()), b);
    }

    void ColorTest::hexIsSplitIntoChannels()
    {
        compare(Color(0x1A338C), 0x1A, 0x33, 0x8C);
    }

    void ColorTest::mixInterpolates()
    {
        const Color from(0, 200, 10);
        const Color to(100, 0, 10);
        compare(mix(from, to, 0.0f), 0, 200, 10);
        compare(mix(from, to, 0.5f), 50, 100, 10);
        compare(mix(from, to, 1.0f), 100, 0, 10);
    }

    void ColorTest::mixClampsAmount()
    {
        const Color from(0, 200, 10);
        const Color to(100, 0, 10);
        compare(mix(from, to, -1.0f), 0, 200, 10);
        compare(mix(from, to, 2.0f), 100, 0, 10);
    }

}

QTEST_GUILESS_MAIN(wavelab::ColorTest)
#include "ColorTest.moc"

#include "dsp/RingBuffer.h"

#include <QtTest>
#include <stdexcept>
#include <vector>

namespace wavelab {

    class RingBufferTest : public QObject
    {
        Q_OBJECT
    private slots:
        void keepsNewestValuesInOrder();
        void partlyFilledBufferStartsWithZeros();
        void clearForgetsEverything();
        void copyToResizesTarget();
        void sizeZeroThrows();
    };

    void RingBufferTest::keepsNewestValuesInOrder()
    {
        RingBuffer<int> buffer(3);
        for (int value = 1; value <= 5; ++value)
            buffer.push(value);
        std::vector<int> out;
        buffer.copyTo(out);
        QCOMPARE(out, (std::vector<int>{3, 4, 5}));
    }

    void RingBufferTest::partlyFilledBufferStartsWithZeros()
    {
        RingBuffer<int> buffer(4);
        buffer.push(7);
        std::vector<int> out;
        buffer.copyTo(out);
        QCOMPARE(out, (std::vector<int>{0, 0, 0, 7}));
    }

    void RingBufferTest::clearForgetsEverything()
    {
        RingBuffer<int> buffer(2);
        buffer.push(1);
        buffer.clear();
        std::vector<int> out;
        buffer.copyTo(out);
        QCOMPARE(out, (std::vector<int>{0, 0}));
    }

    void RingBufferTest::copyToResizesTarget()
    {
        const RingBuffer<int> buffer(2);
        std::vector<int> out(10, 9);
        buffer.copyTo(out);
        QCOMPARE(out, (std::vector<int>{0, 0}));
    }

    void RingBufferTest::sizeZeroThrows()
    {
        QVERIFY_THROWS_EXCEPTION(std::invalid_argument, RingBuffer<int>(0));
    }

}

QTEST_GUILESS_MAIN(wavelab::RingBufferTest)
#include "RingBufferTest.moc"

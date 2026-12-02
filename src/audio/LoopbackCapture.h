#pragma once
#include <cstdint>
#include <memory>
#include "audio/AudioCapture.h"

struct ma_device;

namespace wavelab {

    class LoopbackCapture : public AudioCapture
    {
        Q_OBJECT
    public:
        explicit LoopbackCapture(QObject *parent = nullptr);
        ~LoopbackCapture() override;

        bool start() override;
        void stop() override;
        bool isRunning() const override;
        int sampleRate() const override;

    private:
        static void dataCallback(ma_device *device, void *output, const void *input,
                                 std::uint32_t frameCount);
        std::unique_ptr<ma_device> m_device;
        bool m_running = false;
        int m_sampleRate = 48000;
    };

}
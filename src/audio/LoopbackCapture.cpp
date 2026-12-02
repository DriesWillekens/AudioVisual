#include "audio/LoopbackCapture.h"
#include "miniaudio.h"
#include <QList>
#include <QDebug>

namespace wavelab {

    LoopbackCapture::LoopbackCapture(QObject *parent)
        : AudioCapture(parent)
    {
    }

    LoopbackCapture::~LoopbackCapture()
    {
        stop();
    }

    bool LoopbackCapture::start()
    {
        if (m_running)
            return true;

        ma_device_config config = ma_device_config_init(ma_device_type_loopback);
        config.capture.format = ma_format_f32;
        config.capture.channels = 2;
        config.sampleRate = 0;
        config.dataCallback = &LoopbackCapture::dataCallback;
        config.pUserData = this;

        m_device = std::make_unique<ma_device>();
        if (ma_device_init(nullptr, &config, m_device.get()) != MA_SUCCESS) {
            m_device.reset();
            emit errorOccurred("Kon het afspeelapparaat niet openen voor loopback-capture.");
            return false;
        }

        m_sampleRate = static_cast<int>(m_device->sampleRate);

        if (ma_device_start(m_device.get()) != MA_SUCCESS) {
            ma_device_uninit(m_device.get());
            m_device.reset();
            emit errorOccurred("Kon de audio-capture niet starten.");
            return false;
        }

        m_running = true;
        return true;
    }

    void LoopbackCapture::stop()
    {
        if (m_device){
            ma_device_uninit(m_device.get());
            m_device.reset();
        }
        m_running = false;
    }

    bool LoopbackCapture::isRunning() const
    {
        return m_running;
    }

    int LoopbackCapture::sampleRate() const
    {
        return m_sampleRate;
    }

    void LoopbackCapture::dataCallback(ma_device *device, void *, const void *input, std::uint32_t frameCount){
        auto *self = static_cast<LoopbackCapture *>(device->pUserData);
        if (!self || !input)
            return;
        
        const float *in = static_cast<const float *>(input);

        QList<float> mono;
        mono.reserve(static_cast<qsizetype>(frameCount));
        for (std::uint32_t i = 0; i < frameCount; ++i)
            mono.append(0.5f * (in[2 * i] + in[2 * i + 1]));
        
        emit self->samplesReady(mono);
    }

}
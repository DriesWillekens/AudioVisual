#pragma once
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace wavelab {

    // Vereiste 34: 34.useful template function or class
    // RingBuffer<T> onthoudt de laatste N waarden: is hij vol, dan overschrijft een nieuwe waarde de
    // oudste, zonder iets te verschuiven of geheugen te reserveren. SpectrumAnalyzer gebruikt
    // RingBuffer<float> voor de laatste 2048 samples. Door de template werkt dezelfde code ook voor
    // andere types; de unit tests gebruiken bijvoorbeeld RingBuffer<int>.
    template <typename T>
    class RingBuffer
    {
    public:
        explicit RingBuffer(std::size_t size) : m_data(size)
        {
            if (size == 0)
                throw std::invalid_argument("Een ringbuffer moet minstens 1 plaats hebben");
        }

        std::size_t size() const { return m_data.size(); }

        void push(const T &value)
        {
            m_data[m_writePos] = value;
            m_writePos = (m_writePos + 1) % m_data.size();
        }

        void clear()
        {
            std::fill(m_data.begin(), m_data.end(), T{});
            m_writePos = 0;
        }

        // Vereiste 43: 43.2 useful (modern) call-by-references
        // copyTo() vult de vector van de oproeper via een referentie, van oudste naar nieuwste waarde.
        // SpectrumAnalyzer geeft telkens dezelfde vector mee, zodat er niet bij elke FFT (~94 keer per
        // seconde) nieuw geheugen nodig is. De tweede call-by-reference is Fft::transform().
        void copyTo(std::vector<T> &out) const
        {
            out.resize(m_data.size());
            const auto oldest = m_data.begin() + static_cast<std::ptrdiff_t>(m_writePos);
            std::rotate_copy(m_data.begin(), oldest, m_data.end(), out.begin());
        }

    private:
        std::vector<T> m_data;
        std::size_t m_writePos = 0;  // plaats van de oudste waarde
    };

}

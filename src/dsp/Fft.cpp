#include "dsp/Fft.h"
#include <cmath>
#include <stdexcept>
#include <utility>

namespace wavelab {

    bool Fft::isPowerOfTwo(std::size_t n)
    {
        return n != 0 && (n & (n - 1)) == 0;
    }

    void Fft::transform(std::vector<std::complex<float>> &data)
    {
        const std::size_t n = data.size();
        if (!isPowerOfTwo(n))
            throw std::invalid_argument("FFT-lengte moet een macht van 2 zijn");

        // 1. Bit-reversal permutatie
        for (std::size_t i = 1, j = 0; i < n; ++i) {
            std::size_t bit = n >> 1;
            for (; j & bit; bit >>= 1)
                j ^= bit;
            j ^= bit;
            if (i < j)
                std::swap(data[i], data[j]);
        }

        // 2. Butterflies: blokken van 2, 4, 8, ... n
        const double pi = std::acos(-1.0);
        for (std::size_t len = 2; len <= n; len <<= 1) {
            const double angle = -2.0 * pi / static_cast<double>(len);
            const std::complex<float> wLen(static_cast<float>(std::cos(angle)),
                                           static_cast<float>(std::sin(angle)));
            for (std::size_t start = 0; start < n; start += len) {
                std::complex<float> w(1.0f, 0.0f);
                for (std::size_t k = 0; k < len / 2; ++k) {
                    const std::complex<float> even = data[start + k];
                    const std::complex<float> odd = data[start + k + len / 2] * w;
                    data[start + k] = even + odd;
                    data[start + k + len / 2] = even - odd;
                    w *= wLen;
                }
            }
        }
    }

}

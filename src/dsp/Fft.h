#pragma once
#include <complex>
#include <cstddef>
#include <vector>

namespace wavelab {

    // Iteratieve radix-2 Cooley-Tukey FFT (in-place).
    // De lengte van de data moet een macht van 2 zijn.
    class Fft
    {
    public:
        static bool isPowerOfTwo(std::size_t n);
        static void transform(std::vector<std::complex<float>> &data);
    };

}

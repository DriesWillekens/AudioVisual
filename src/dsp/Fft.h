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

        // Vereiste 43: 43.2 useful (modern) call-by-references
        // transform() rekent rechtstreeks in de vector van de oproeper en geeft het resultaat daar ook
        // in terug. Met call-by-value zou de FFT op een kopie werken en was het resultaat verloren. Een
        // referentie kan, anders dan een pointer, niet nullptr zijn. De tweede is RingBuffer::copyTo().
        static void transform(std::vector<std::complex<float>> &data);
    };

}

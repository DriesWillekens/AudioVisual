#pragma once
#include <algorithm>
#include <cstdint>

namespace wavelab {

    // RGB-kleur met één byte per kanaal (0..255), in dezelfde volgorde als de GPU ze leest.
    class Color
    {
    public:
        Color(std::uint8_t r, std::uint8_t g, std::uint8_t b) : m_r(r), m_g(g), m_b(b) {}

        // Vereiste 26: 26.constructor forwarding
        // Deze constructor aanvaardt een hexadecimale kleurcode zoals in een kleurkiezer (0x1A338C). Hij
        // splitst de code in drie bytes en geeft die door aan de constructor hierboven, zodat de
        // members maar op één plaats ingevuld worden.
        explicit Color(std::uint32_t hex)
            : Color(static_cast<std::uint8_t>(hex >> 16), static_cast<std::uint8_t>(hex >> 8),
                    static_cast<std::uint8_t>(hex))
        {
        }

        // Vereiste 23: 23.at least 2 copy constructors
        // Elke vertex bewaart zijn eigen kopie van een kleur. Color bezit geen pointers, dus elk kanaal
        // gewoon overnemen is juist en = default doet precies dat. De tweede copy constructor staat in
        // AppSettings; MainWindow::saveSettings() gebruikt die om eerst op een kopie te werken.
        Color(const Color &other) = default;
        Color &operator=(const Color &other) = default;

        std::uint8_t red() const { return m_r; }
        std::uint8_t green() const { return m_g; }
        std::uint8_t blue() const { return m_b; }

        // Vereiste 35: 35.useful friend function or class
        // mix() behandelt twee kleuren gelijkwaardig en is daarom geen member van één van beide:
        // mix(low, high, t) leest natuurlijker dan low.mix(high, t). Als friend mag de functie de
        // private kanalen rechtstreeks lezen, zonder dat die voor alle andere code open staan.
        friend Color mix(const Color &from, const Color &to, float t);

    private:
        // Vereiste 37: 37.2 useful unsigned chars or other better usage of memory efficient type
        // Een kleurkanaal heeft maar 256 waarden nodig, dus één byte (uint8_t = unsigned char) volstaat
        // in plaats van een float van 4 bytes. Een Vertex (GeometryEffect.h) krimpt zo van 20 naar 12
        // bytes. Dat telt, want alle vertices gaan bij elk beeld opnieuw naar de videokaart.
        std::uint8_t m_r;
        std::uint8_t m_g;
        std::uint8_t m_b;
    };

    // Vereiste 33: 33.correct usage of inline function
    // mix() staat in een header die door meerdere .cpp-bestanden gebruikt wordt. Zonder inline zou elk
    // daarvan een eigen definitie krijgen en geeft de linker "multiple definition". De functie is kort en
    // wordt per balk en per spaak opgeroepen, dus de compiler kan de oproep ook echt wegwerken.
    // t = 0 geeft 'from', t = 1 geeft 'to'; waarden daarbuiten worden begrensd.
    inline Color mix(const Color &from, const Color &to, float t)
    {
        const float amount = std::clamp(t, 0.0f, 1.0f);
        const auto channel = [amount](std::uint8_t a, std::uint8_t b) {
            return static_cast<std::uint8_t>(a + (b - a) * amount + 0.5f);
        };
        return Color(channel(from.m_r, to.m_r), channel(from.m_g, to.m_g), channel(from.m_b, to.m_b));
    }

}

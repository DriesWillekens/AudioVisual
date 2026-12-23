#include "settings/AppSettings.h"

#include <fstream>
#include <stdexcept>
#include <system_error>

namespace wavelab {

    namespace {
        constexpr int kMinSize = 200;
        constexpr int kMaxSize = 10000;

        // Strenger dan std::stoi: "600abc" is ook fout
        int parseInt(const std::string &text)
        {
            std::size_t used = 0;
            const int value = std::stoi(text, &used);
            if (used != text.size())
                throw std::invalid_argument("geen geheel getal: " + text);
            return value;
        }
    }

    const std::string &AppSettings::effectName() const
    {
        return m_effectName;
    }

    void AppSettings::setEffectName(const std::string &name)
    {
        m_effectName = name;
    }

    int AppSettings::windowWidth() const
    {
        return m_windowWidth;
    }

    int AppSettings::windowHeight() const
    {
        return m_windowHeight;
    }

    void AppSettings::setWindowSize(int width, int height)
    {
        if (width < kMinSize || width > kMaxSize || height < kMinSize || height > kMaxSize)
            throw std::invalid_argument("venstergrootte buiten het toegelaten bereik");
        m_windowWidth = width;
        m_windowHeight = height;
    }

    // Vereiste 47: 47.useful usage of (modern) file-I/O
    // load() en save() bewaren het gekozen effect en de venstergrootte in een tekstbestand, zodat
    // WaveLab opent zoals je het afsloot. std::ifstream/std::ofstream sluiten het bestand zelf in
    // hun destructor, ook als er halverwege een exception komt. std::filesystem controleert of het
    // bestand bestaat en maakt de map aan bij de eerste keer opslaan.
    AppSettings AppSettings::load(const std::filesystem::path &file)
    {
        AppSettings settings;
        if (!std::filesystem::exists(file))
            return settings;

        std::ifstream in(file);
        if (!in)
            throw std::runtime_error("Instellingen konden niet geopend worden");

        int width = settings.m_windowWidth;
        int height = settings.m_windowHeight;
        std::string line;
        try {
            while (std::getline(in, line)) {
                if (line.empty())
                    continue;
                const std::size_t separator = line.find('=');
                if (separator == std::string::npos)
                    throw std::invalid_argument("regel zonder '=': " + line);

                const std::string key = line.substr(0, separator);
                const std::string value = line.substr(separator + 1);
                if (key == "effect")
                    settings.setEffectName(value);
                else if (key == "width")
                    width = parseInt(value);
                else if (key == "height")
                    height = parseInt(value);
                // Onbekende sleutels negeren: zo blijft een bestand van een nieuwere versie leesbaar
            }
            settings.setWindowSize(width, height);
        } catch (const std::logic_error &error) {
            // std::invalid_argument en std::out_of_range (std::stoi) worden één duidelijke fout
            throw std::runtime_error(std::string("Instellingen zijn beschadigd: ") + error.what());
        }
        return settings;
    }

    void AppSettings::save(const std::filesystem::path &file) const
    {
        std::error_code ignored;  // mislukt dit, dan mislukt het openen hieronder ook
        std::filesystem::create_directories(file.parent_path(), ignored);

        std::ofstream out(file, std::ios::trunc);
        out << "effect=" << m_effectName << '\n'
            << "width=" << m_windowWidth << '\n'
            << "height=" << m_windowHeight << '\n';
        out.flush();
        if (!out)
            throw std::runtime_error("Instellingen konden niet opgeslagen worden");
    }

}

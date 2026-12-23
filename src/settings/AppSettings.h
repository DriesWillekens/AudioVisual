#pragma once
#include <filesystem>
#include <string>

namespace wavelab {

    // Instellingen die bewaard blijven tussen twee sessies: het gekozen effect en de venstergrootte.
    // Het bestand bestaat uit regels van de vorm sleutel=waarde.
    class AppSettings
    {
    public:
        AppSettings() = default;
        AppSettings(const AppSettings &other) = default;  // zie vereiste 23 in Color.h
        AppSettings &operator=(const AppSettings &other) = default;

        const std::string &effectName() const;
        void setEffectName(const std::string &name);

        int windowWidth() const;
        int windowHeight() const;
        void setWindowSize(int width, int height);  // std::invalid_argument buiten het bereik

        // Bestaat het bestand niet (eerste start), dan krijg je de standaardwaarden.
        // Gooit std::runtime_error als het bestand onleesbaar of beschadigd is.
        static AppSettings load(const std::filesystem::path &file);

        // Maakt de map aan indien nodig. Gooit std::runtime_error als schrijven mislukt.
        void save(const std::filesystem::path &file) const;

    private:
        std::string m_effectName = "Bars";
        int m_windowWidth = 1000;
        int m_windowHeight = 600;
    };

}

# WaveLab

WaveLab is een muziekvisualizer voor Windows, geschreven in C++17 met Qt 6 en OpenGL.
Het programma vangt het geluid op dat via de standaard luidsprekers van Windows speelt
(WASAPI-loopback), berekent met een FFT het frequentiespectrum en tekent dat live als
animatie. Je kiest tijdens het afspelen tussen verschillende effecten.

## Functies

- Live audio-capture van alles wat op de pc speelt (Spotify, YouTube, ...) via WASAPI-loopback ([miniaudio](https://miniaud.io/))
- Zelfgeschreven radix-2 FFT met Hann-venster, verdeeld in 32 logaritmische frequentiebanden
- OpenGL 3.3-rendering met shaders
- Twee effecten, live te wisselen via een keuzelijst:
  - **Bars**: klassieke spectrumbalken
  - **Radial**: spaken rond een cirkel met een schijf die meepulseert met de bas
- Volumemeter
- Het gekozen effect en de venstergrootte worden bewaard voor de volgende keer

## UML

**Vereiste 1: 1.UML diagram of the entire planned project**

Het klassendiagram toont alle klassen die nu in de code staan, met hun attributen, methodes
(parameters en returntypes), zichtbaarheid en onderlinge relaties (overerving, compositie en
afhankelijkheden). Klassen en relaties die nog gepland zijn (SpectrumAnalyzerTest voor de unit
tests, EffectDecorator om effecten te stapelen en de koppeling met Spotify) staan grijs en
gestippeld. Notities in het diagram leggen de gegevensstroom via signals/slots en het eigendom
van de objecten uit.

![UML-klassendiagram van WaveLab](Docs/UML/AudioVisual-uml.png)

Het bewerkbare bronbestand is [Docs/UML/AudioVisual-uml.drawio](Docs/UML/AudioVisual-uml.drawio)
(te openen met [draw.io](https://app.diagrams.net)).

## Bouwhandleiding

**Vereiste 20: 20.working build manual as readme on GitHub (project must be possible to build from scratch on a clean PC)**

Deze stappen zijn getest door de repository vers te klonen en te bouwen op Windows 11.

### Vereisten

| Wat | Versie |
|---|---|
| Besturingssysteem | Windows 10 of 11 (64-bit). WASAPI-loopback bestaat alleen op Windows. |
| Grafische kaart | Ondersteuning voor OpenGL 3.3 (elke gpu van de laatste 10 jaar) |
| Qt | 6.12.0, kit *MinGW 13.1.0 64-bit* |
| Qt-modules | Qt Widgets, Qt OpenGL Widgets, Qt Network, **Qt Network Authorization** |
| CMake | 3.21 of nieuwer (wordt meegeïnstalleerd met Qt) |

De externe library **miniaudio 0.11.26** zit al in de repository
(`third_party/miniaudio/miniaudio.h`). Die moet je niet apart installeren.

### Stap 1: Qt installeren

1. Download de **Qt Online Installer** via <https://www.qt.io/download-qt-installer> en meld je aan
   met een (gratis) Qt-account.
2. Kies **Custom installation** en vink het volgende aan:
   - `Qt` → `Qt 6.12.0` → **MinGW 13.1.0 64-bit**
   - `Qt` → `Qt 6.12.0` → `Additional Libraries` → **Qt Network Authorization**
   - `Qt` → `Build Tools` → **MinGW 13.1.0 64-bit**, **CMake** en **Ninja**
   - `Qt` → `Qt Creator` (staat standaard aan)
3. Rond de installatie af (standaard in `C:\Qt`).

### Stap 2: de code ophalen

```powershell
git clone https://github.com/DriesWillekens/AudioVisual.git
```

Of download de zip via de groene knop **Code** → **Download ZIP** en pak hem uit.

### Stap 3a: bouwen en starten met Qt Creator (aangeraden)

1. Open Qt Creator → **File** → **Open File or Project...** → kies `CMakeLists.txt` in de map `AudioVisual`.
2. Selecteer de kit **Desktop Qt 6.12.0 MinGW 64-bit** en klik op **Configure Project**.
3. Druk op **Ctrl+R** (of de groene ▶ linksonder) om te bouwen en te starten.

### Stap 3b: bouwen via de opdrachtregel (alternatief)

Open PowerShell in de map `AudioVisual` en voer uit (pas `C:\Qt` aan als je Qt elders installeerde):

```powershell
$env:PATH = "C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;C:\Qt\6.12.0\mingw_64\bin;$env:PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:/Qt/6.12.0/mingw_64
cmake --build build
.\build\AudioVisual.exe
```

Wil je de `.exe` starten op een pc zonder Qt, verzamel dan eerst de Qt-dll's naast het programma:

```powershell
C:\Qt\6.12.0\mingw_64\bin\windeployqt.exe .\build\AudioVisual.exe
```

## Unit tests

De tests controleren de FFT, de frequentiebanden, de ringbuffer, het mengen van kleuren en het lezen
en schrijven van de instellingen.
Ze worden samen met het programma gebouwd. Voer ze uit na stap 3b, in hetzelfde PowerShell-venster:

```powershell
ctest --test-dir build --output-on-failure
```

## Gebruik

1. Speel muziek af op je pc via de standaard luidsprekers of hoofdtelefoon.
2. Klik op **Start capture**. De volumemeter en de visualisatie beginnen te bewegen.
3. Kies een effect in de keuzelijst **Effect** (Bars of Radial). Dat kan ook tijdens de capture.
4. Klik op **Stop capture** om te stoppen.

### Problemen oplossen

- **Niets beweegt:** controleer dat het Windows-volume en het volume van je muziekspeler niet op nul staan.
  Loopback vangt het geluid op ná het Windows-volume. Controleer ook dat de muziek via het
  **standaard** afspeelapparaat speelt (luidsprekericoon in de taakbalk).
- **Foutmelding bij het linken: `cannot open output file AudioVisual.exe: Permission denied`:**
  het programma draait nog. Sluit het eerst en bouw opnieuw.

## Bugtickets

**Vereiste 55: 55.report a bug ticket on another project**

- Project: [kingdom-td](https://github.com/Matteo757/kingdom-td), een tower defense-spel van Matteo757
- Ticket: [Soldaten van barracks houden vijanden tegen terwijl ze nog ver weg zijn](https://github.com/Matteo757/kingdom-td/issues/3)

Na het verplaatsen van de vlag van een barracks stoppen vijanden bij die vlag meteen, terwijl de
soldaten er nog naartoe lopen. De oorzaak zit in `BarracksTower::update()`: de code vergelijkt de
plaats van de vijand met die van de vlag in plaats van met die van de soldaat. Het ticket bevat de
stappen om de bug na te spelen, het verwachte en het echte gedrag, de vermoedelijke oorzaak en de
geteste versie.

## Projectstructuur

```
AudioVisual/
├── main.cpp                 opstarten: OpenGL 3.3-context + hoofdvenster
├── CMakeLists.txt
├── Docs/UML/                klassendiagram (.drawio + .png)
├── src/
│   ├── audio/               AudioCapture (abstract), LoopbackCapture (miniaudio)
│   ├── dsp/                 Fft, RingBuffer, SpectrumAnalyzer
│   ├── effects/             Effect, GeometryEffect, BarsEffect, RadialEffect, EffectFactory, Color
│   ├── settings/            AppSettings (instellingen in een tekstbestand)
│   ├── spotify/             SpotifyClient, Track (gepland)
│   └── ui/                  MainWindow, VisualizerWidget
├── tests/                   unit tests (Qt Test)
└── third_party/miniaudio/   externe library (header-only)
```

Alle eigen klassen zitten in de namespace `wavelab`.

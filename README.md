# WaveLab

<img src="resources/wavelab.png" alt="Logo van WaveLab" width="96">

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
- Koppeling met Spotify: cover, titel, artiest, album en voortgang van het nummer dat speelt,
  met knoppen voor vorige, afspelen/pauzeren en volgende
- Thema's voor de hele app: zes ingebouwde, zelf thema's maken met een live voorbeeld, of automatisch de
  kleuren van de Spotify-cover overnemen
- Het gekozen effect, het thema, de venstergrootte en de Spotify Client ID worden bewaard voor de volgende keer

## UML

**Vereiste 1: 1.UML diagram of the entire planned project**

Het klassendiagram toont alle klassen die nu in de code staan, met hun attributen, methodes
(parameters en returntypes), zichtbaarheid en onderlinge relaties (overerving, compositie en
afhankelijkheden). Ook de koppeling met Spotify, de thema's, de instellingen en de unit tests staan
erin. Wat nog gepland is (EffectDecorator, om effecten te stapelen) staat grijs en gestippeld.
Notities in het diagram leggen de gegevensstroom via signals/slots, de threads en het eigendom van
de objecten uit.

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

De tests controleren de FFT, de frequentiebanden, de ringbuffer, het mengen van kleuren, de volumemeter,
de thema's (ook de kleuren uit een cover en de leesbaarheid van de tekst), het lezen en schrijven van de
instellingen en de koppeling met Spotify. Die laatste gebruikt een nagemaakte server,
dus je hebt er geen Spotify-account of internet voor nodig.
Ze worden samen met het programma gebouwd. Voer ze uit na stap 3b, in hetzelfde PowerShell-venster:

```powershell
ctest --test-dir build --output-on-failure
```

## Gebruik

1. Speel muziek af op je pc via de standaard luidsprekers of hoofdtelefoon.
2. Klik op **Start capture**. De volumemeter en de visualisatie beginnen te bewegen.
3. Kies een effect in de keuzelijst **Effect** (Bars of Radial). Dat kan ook tijdens de capture.
4. Klik op **Stop capture** om te stoppen.

### Thema's

- Kies een thema in de keuzelijst **Thema**. Het venster en de effecten veranderen meteen mee.
- Klik op **Maak thema...** om zelf een naam en vier kleuren te kiezen. Je ziet het resultaat al terwijl
  je kiest. Staat er een eigen thema geselecteerd, dan pas je dat aan.
- Vink **Kleur van cover** aan om bij elk nummer de kleuren van de cover te volgen. Daarvoor moet je
  verbonden zijn met Spotify. Speelt er niets, dan zie je je gekozen thema.

### Spotify verbinden

Dit is optioneel: de visualisatie werkt ook zonder Spotify. Je hebt een **Client ID** nodig. Die maak je
één keer aan. Spotify vraagt dat de eigenaar van de Client ID **Spotify Premium** heeft.

1. Ga naar het [Spotify Developer Dashboard](https://developer.spotify.com/dashboard), meld je aan en
   klik op **Create app**.
2. Vul een naam en beschrijving in en zet bij **Redirect URIs** exact dit adres:
   `http://127.0.0.1:8888/callback`
3. Vink **Web API** aan en bewaar. Kopieer daarna de **Client ID**. Het *client secret* heb je niet nodig.
4. Klik in WaveLab op **Verbind met Spotify**, plak de Client ID en geef toestemming in je browser.
5. Speel een nummer af op Spotify. Binnen 5 seconden verschijnt het onderaan. Klik op de titel om het
   nummer in Spotify te openen. Met de knoppen ernaast ga je naar het vorige of volgende nummer, of
   pauzeer je. Dat bedient het apparaat waarop Spotify speelt, ook als dat je gsm is.

Wil iemand anders dezelfde Client ID gebruiken, voeg die persoon dan toe bij **User Management** in het
dashboard (maximaal vijf).

### Problemen oplossen

- **Niets beweegt:** controleer dat het Windows-volume en het volume van je muziekspeler niet op nul staan.
  Loopback vangt het geluid op ná het Windows-volume. Controleer ook dat de muziek via het
  **standaard** afspeelapparaat speelt (luidsprekericoon in de taakbalk).
- **Foutmelding bij het linken: `cannot open output file AudioVisual.exe: Permission denied`:**
  het programma draait nog. Sluit het eerst en bouw opnieuw.

## Extra: koppeling met Spotify

**Vereiste 60: 60.a nice extra that you think that should deserve grading (stuff you put time in and is not rewarded by an item above)**

WaveLab toont live welk nummer er op je Spotify-account speelt, met de cover, en je kunt het nummer
pauzeren of overslaan.

- **Veilig aanmelden:** OAuth 2.0 met PKCE in je eigen browser. WaveLab ziet je wachtwoord nooit, heeft
  geen client secret nodig en bewaart de tokens niet op schijf.
- **Blijft werken:** een toegangstoken is maar een uur geldig en wordt vanzelf vernieuwd.
- **Zuinig:** er is om de 5 seconden een aanvraag. Daartussen telt de voortgang zelf door. Vraagt Spotify
  om te wachten (HTTP 429), dan doet WaveLab dat.
- **Getest:** `SpotifyClientTest` speelt het hele verloop na met een nagemaakte Spotify-server, ook een
  verlopen token, een geweigerde aanmelding en een account zonder toegang.

De code staat in `src/spotify/` (gegevens ophalen) en `src/ui/NowPlayingWidget` (tonen).

De app kan ook haar kleuren uit de cover halen. `themeFromCover()` telt welke tinten het sterkst
aanwezig zijn, waarbij felle pixels zwaarder wegen dan zwart en wit, en maakt daar een thema van met een
vaste helderheid. Zo blijven de balken en de tekst op elke cover leesbaar.

## Bugtickets

**Vereiste 54: 54.solve bug ticket (with pull request or commit message issue link and issue branch)**

**Ticket 4**

- Ticket: [Volumemeter blijft staan na "Stop capture"](https://github.com/DriesWillekens/AudioVisual/issues/4),
  gemeld door Matteo757
- Branch: `fix/4-volume-meter`

Na **Stop capture** bleef de volumemeter soms gevuld. Er zaten dan nog samples van de audiothread in de
wachtrij, die de meter opnieuw omhoog zetten nadat hij op 0 was gezet. `MainWindow::onSamples()` negeert
nu samples als de capture niet meer loopt. `MainWindowTest` speelt dit na: zonder de oplossing faalt de test.

**Ticket 6**

- Ticket: [One invalid line in settings.ini discards all settings, and the next save overwrites the file](https://github.com/DriesWillekens/AudioVisual/issues/6),
  gemeld door ArneCannaerts
- Branch: `fix/6-settings-loss`

Eén foute regel in `settings.ini` wiste alle instellingen, ook eigen thema's en de Client ID. Nu slaat
`AppSettings::load()` enkel de foute regel over. `save()` schrijft eerst naar een tijdelijk bestand en
vervangt dan pas het echte, zodat een crash het vorige bestand niet beschadigt. Een te groot venster wordt
begrensd in plaats van het bewaren te blokkeren. Is het bestand niet leesbaar, dan overschrijft WaveLab
het niet. `AppSettingsTest` en `MainWindowTest` controleren dit.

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
│   ├── spotify/             SpotifyClient, PlaybackState, Track
│   ├── theme/               Theme, CoverTheme (kleuren uit een cover)
│   └── ui/                  MainWindow, VisualizerWidget, NowPlayingWidget, ThemeControls, ThemeDialog
├── resources/               logo (.svg als bron, .ico voor het programma, .png voor deze README)
├── tests/                   unit tests (Qt Test)
└── third_party/miniaudio/   externe library (header-only)
```

Alle eigen klassen zitten in de namespace `wavelab`.

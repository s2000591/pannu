# Pannu 0.1

Pannuhuonelabyrintti. Pump hiljenee noin 17–24 sekunnin ajaksi 34 sekunnin kierrossa.
Dread kasvattaa jännitettä ennen katkosta ja tuo esiin matalan huojunnan hiljaisuudessa.
Presence ohjaa lähestyviä iskuja. Lost muuttaa kaikua, soinnin vaihetta ja putkien
paikkaa stereokuvassa. Steam säätää venttiilejä, Pipes soitettavaa runkoa ja Echo heijastuksia.
Joku käytävässä -oton arvot ovat 0.38 0.13 0.96 0.95 0.8 0.9 0.93 0.93.

16-ääninen stereo, velocity ja pitch bend ±2 puolisävelaskelta. Kaikki äänet syntyvät synteesillä.
Ympäristön kello käy myös koskettimien ollessa vapaina. Bloom säätää nousua ja jälkisointia.

Säätimet järjestyksessä (liukusäätimet 0–1)

Pipes, Pump, Presence, Lost, Bloom, Dread, Steam, Echo

## Kääntäminen

CMake 3.22+, C++20 ja verkkoyhteys JUCE 8.0.6:n hakemiseen.
Windowsissa Visual Studio 2022 ja Desktop development with C++.

    cmake -S . -B build
    cmake --build build --config Release

VST3 ja Standalone löytyvät build/Pannu_artefacts/Release-kansiosta.
Ensiversiossa on JUCE-vakioeditori. Standalone tarvitsee MIDI-syötteen.

## Kuuntelutesti

Riippumaton renderöijä soittaa yhtä sointua 33 sekuntia ja jättää 12 sekuntia hännälle.
Valinnaiset argumentit ovat säätimien järjestyksessä.
Esimerkki Bashissa tai Windowsin cmd:ssä valmiilla render-ohjelmalla.

    g++ -O3 -std=c++20 render.cpp -o render
    ./render | ffmpeg -f f32le -ar 48000 -ac 2 -i - -b:a 320k demo.mp3

Testi tarkistaa hiljaisuuden, äänten kierrätyksen, lähtötason ja lyhyen hännän kolmella näytetaajuudella.

    g++ -O3 -std=c++20 test.cpp -o test-engine
    ./test-engine

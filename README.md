# Pannu 0.3.1

DAW:n valmistajaluettelossa plugin löytyy nimellä **Attic Workshop**. Aiempi asetustunnus säilyy.

Pannu on soitettava pannuhuonelabyrintti. Venttiili naksahtaa kahdesti ja viheltää.
Kun palaat sen luo, ääni heijastuu paljon kauempaa. Samalla pumpun rahina
voimistuu. Onko laakerissa vikaa vai kuuletko koneen paremmin tästä kohdasta?

16 stereoääntä, kosketusvoimakkuus ja pitch bend ±2 puolisävelaskelta. Kaikki
äänet syntyvät reaaliajassa synteesillä. Rakennuksen kello käy myös silloin,
kun koskettimet ovat vapaina. Äänimaisema avautuu soittamalla.

## Miksi tuttu huone tuntuu vieraalta?

- Ilmavirran kohina herättää kullekin sävelelle kolme resonanssia. Alin seuraa
  kosketinta. Kaksi ylempää ovat lähellä umpiputken parittomia osasäveliä ja
  elävät paineen mukana. Myös venttiilin napsahdus saa pidetyt putket soimaan.
  Näin yhden soinnun väri muuttuu, vaikka sormet pysyisivät paikallaan.
- Sama kaksoisnapahdus ja noin 699 Hz:n vihellys palaavat 11,8 sekunnin välein.
  Lyhyt oven heijastus (24 ms) ja pitkä hallin heijastus (153 ms) vaihtavat
  vähitellen painoa. Porraskäytävä lisää 97 ms:n heijastuksen. Viiveajat pysyvät
  kiinteinä, jotta tilan muutos ei taivuta sävelkorkeutta.
- Laakerin hankaus noudattaa aluksi moottorin sykettä. Pysähdyksen jälkeen
  se jatkuu vielä hetken. Sen voimakkuus riippuu myös huoneesta. Seuraavan
  pysähdyksen ajankohta vaihtelee, joten tuttu kulkureitti ja koneen käynti
  ajautuvat erilleen.

## Säätimet järjestyksessä

Arvot ovat välillä 0–1. Taulukko kuvaa uuden Maze-tilan.

| Säädin | Vaikutus |
|---|---|
| Pipes | Koskettimilla soitettavan putkiston voimakkuus |
| Pump | Pumpun matala moottoriääni |
| Presence | Venttiilin kaksoisnapahdus ja sen vaikutus sointuun |
| Lost | Tilan heijastusten ja äänten sijainnin vaihtelu |
| Bloom | Soinnun nousu, jälkisoitto ja resonanssien vaimeneminen |
| Dread | Epäilyttävän hankauksen voimakkuus |
| Steam | Virtaus, venttiilin vihellys ja painepurkausten vaikutus putkiin |
| Echo | Heijastusten voimakkuus |
| Maze | 0 = alkuperäinen Pannu 0.1, 1 = uusi putkisto, välillä näiden sekoitus |

Vanhat kahdeksan säätimen tallennukset avautuvat automaattisesti arvolla Maze 0.
Silloin katkos on entisessä 34 sekunnin kierrossa ja Dread tuo katkokseen matalan
huojunnan. Komentorivillä vanhaan ottoon lisätään yhdeksänneksi argumentiksi 0.
Esimerkiksi Joku käytävässä on 0.38 0.13 0.96 0.95 0.8 0.9 0.93 0.93 0.

## Kuuntelukokeet

Kaikissa otoissa sama sointu soi 33 sekuntia ja hiipuu 12 sekuntia. Ajat
lasketaan moottorin käynnistyksestä. Kokeile seuraavia renderöijän argumentteja.

| Ote | Argumentit | Kuuntelukohta |
|---|---|---|
| Pannuhuonelabyrintti | oletus, ei argumentteja | Vertaa samaan sointuun Maze 0 -asetuksella. |
| Sama ovi, eri huone | .34 .36 .95 1 .68 .27 .9 1 1 | Napsahdukset 2,1 / 13,9 / 25,7 s ja niiden eri heijastukset. |
| Laakerivika? | .2 .84 .33 .81 .66 1 .22 .72 1 | Pumppu vaikenee 16,5 s ja käynnistyy uudelleen 24,2 s. |
| Höyrypillit | .92 .09 .16 .45 .85 .13 .96 .81 1 | Miten sointu hengittää, kun pumppu hiljenee? |

## Kääntäminen

CMake 3.22+, C++20 ja verkkoyhteys JUCE 8.0.6:n hakemiseen.
Windowsissa Visual Studio 2022 ja Desktop development with C++.

    cmake -S . -B build
    cmake --build build --config Release

VST3 ja Standalone löytyvät build/Pannu_artefacts/Release-kansiosta.
Standalone tarvitsee MIDI-syötteen.

## Kuuntelutesti

Riippumaton renderöijä soittaa yhtä sointua 33 sekuntia ja jättää 12 sekuntia hännälle.
Valinnaiset argumentit ovat säätimien järjestyksessä.
Esimerkki Bashissa tai Windowsin cmd:ssä valmiilla render-ohjelmalla.

    g++ -O3 -std=c++20 render.cpp -o render
    ./render | ffmpeg -f f32le -ar 48000 -ac 2 -i - -b:a 320k demo.mp3

Testi tarkistaa venttiilin ajoituksen, jälkikäynnin, heijastusajat sekä hiljaisuuden, äänten kierrätyksen, lähtötason ja lyhyen hännän kolmella näytetaajuudella.

    g++ -O3 -std=c++20 test.cpp -o test-engine
    ./test-engine

## Käyttöliittymä 0.3.1

Ensimmäisellä avauksella käytetään yhteistä oletusta tai Studio Dark -teemaa.

Yläpalkissa on kuusi standarditeemaa ja 75–200 % zoomaus. Set default tallentaa yhteisen teeman ja koon. Default seuraa yhteistä valintaa seuraavalla avauskerralla. Teema ja koko valitaan erikseen, ja kokovalikko näyttää todellisen koon. Ulkoasu on käyttäjäkohtainen. Äänipresetit ja automaatiot eivät sisällä teemaa.

**Uutta 0.3.1:ssä:** julkaisijan näkyvä nimi on Attic Workshop (ennen Vuohi). Pluginin tunniste ei muuttunut, joten vanhat projektit löytävät sen. Aiemmin valittu teema luetaan vanhasta asetuskansiosta. Yhteisestä kehyksestä tulivat näkyvä kytkin vaaleissa teemoissa, isännän mukana vaihtuva ohjelmavalikko, teemaa seuraavat työkaluvihjeet ja nollasta alkava kaari kaksisuuntaisissa säätimissä.

CMake hakee myös [UI-kirjaston](https://github.com/s2000591/kirjasto/blob/main/docs/PluginUI.md) lukitun version. Paikallinen kokeilu onnistuu lisäämällä konfigurointiin `-DFETCHCONTENT_SOURCE_DIR_KIRJASTO=C:/dev/kirjasto`. Pelkkä renderöijä toimii edelleen ilman JUCEa ja käyttöliittymää (`-DBUILD_PLUGIN=OFF`).

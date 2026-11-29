# Dad Joke Dashboard

En Qt 6 / QML-app som henter dad jokes fra [icanhazdadjoke.com](https://icanhazdadjoke.com/api).
Du kan få en tilfeldig vits eller søke etter vitser. Søket kan sorteres, deles i sider og vise detaljer om hver vits.
All nettverkskode og JSON-tolkning ligger i C++. QML viser bare dataene.

![Søk-fanen](testdocs/images/test3.png)

## Funksjoner

**Tilfeldig-fanen**
- Viser én tilfeldig vits med ID.
- «Punchline» viser punchlinen under setup. «Ny vits» henter en ny vits og skjuler punchlinen igjen.

**Søk-fanen**
- Søk på et ord med søkeknappen eller Enter.
- Sorter treffene: standard rekkefølge (som fra API-et), A–Å eller kortest først.
- Velg 10, 20 eller 30 treff per side, og bla med «Forrige» og «Neste».
- Statistikk over listen, for eksempel «13 treff · side 1 av 2», eller «Ingen vitser funnet for «…»».
- Klikk på en vits for å åpne detaljpanelet med full tekst, ID, antall ord og en lenke til vitsen på icanhazdadjoke.com.
- «Oppdater» henter samme søk og side på nytt.

**Begge fanene**
- Lasteindikator mens appen venter på svar. Knappene er slått av mens et kall pågår.
- Rød feilmelding ved nettverksfeil, ugyldige data eller for mange forespørsler.
- Lys og mørk modus. Appen starter i samme modus som systemet.

## API

Appen bruker to endepunkter. Ingen API-nøkkel trengs.

| Endepunkt | Brukes til |
|---|---|
| `GET https://icanhazdadjoke.com/` | Én tilfeldig vits |
| `GET https://icanhazdadjoke.com/search?term=&page=&limit=` | Søk. `limit` er maks 30 |

Alle kall sender `Accept: application/json` og en egen `User-Agent`, slik API-et ber om.

## Arkitektur

Koden er delt i tre lag: henting (`src/api`), lagring og logikk (`src/core`), og visning (`qml`).

### C++

| Fil | Ansvar |
|---|---|
| `src/api/apiclient.*` | Eier `QNetworkAccessManager`. Sender GET-kall med 10 s timeout og bare ett kall om gangen. Sjekker svaret i denne rekkefølgen: HTTP 429, nettverksfeil, ugyldig JSON. Gjør feil om til norske meldinger. |
| `src/api/jokeservice.*` | Kjenner icanhazdadjoke. Bygger URL-ene og tolker JSON til `struct Joke` og `struct SearchPage`. Deler hver vits i setup og punchline ved første «?». Hopper over vitser uten tekst i søket. |
| `src/core/jokemodel.*` | `QAbstractListModel` med søkeresultatene. Rollene er `jokeId`, `setup`, `punchline` og `wordCount`. Sorterer i C++. |
| `src/core/jokecontroller.*` | `QML_SINGLETON` og broen til QML. Eier `JokeService` og `JokeModel`, har alle properties QML binder til, og funksjonene QML kaller (`fetchRandom`, `search`, `nextPage`, `previousPage`, `setPageSize`, `setSortMode`, `select`, `refresh`, `showPunchline`). |

### QML

| Fil | Ansvar |
|---|---|
| `qml/Main.qml` | Vinduet: tittel, lasteindikator, temaknapp, fanene og feilmeldingen. Kobler komponentene under til `JokeController`. |
| `qml/AppButton.qml` | Felles knappestil for hele appen. |
| `qml/JokeCard.qml` | Kortet med den tilfeldige vitsen. |
| `qml/StatsRow.qml` | «Forrige», statistikken og «Neste». |
| `qml/JokeDelegate.qml` | Én rad i søkelisten. |
| `qml/DetailPanel.qml` | Detaljpanelet for vitsen du har valgt. |

Komponentene kjenner ikke `JokeController`. De får data inn som properties og sender klikk ut som signaler.
Det er bare `Main.qml` som kobler dem til kontrolleren.

## Bygg og kjør

Krever Qt 6.10 eller nyere (modulene `Quick` og `Network`) og CMake 3.16 eller nyere. Utviklet og testet med Qt 6.11.2 på macOS.

**Med Qt Creator:** Åpne `CMakeLists.txt`, velg et Qt 6-kit og trykk Run.

**Fra terminalen:**

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=<sti til Qt>   # for eksempel ~/Qt/6.11.2/macos
cmake --build build
```

Start appen:

```sh
open build/appDadJokeDashboard.app            # macOS
./build/appDadJokeDashboard                   # Linux
build\appDadJokeDashboard.exe                 # Windows
```

## Testing

Testene er dokumentert i [testdocs/tested.md](testdocs/tested.md), med skjermbilder i `testdocs/images/`.
De dekker henting og visning, oppdatering, interaksjonene, nettverksfeil, ugyldige data, tomt søk, gjentatte kall og HTTP 429.

`src/testdata/` har lagrede svar fra API-et til testene:

| Fil | Innhold |
|---|---|
| `random.json` | Svar fra `GET /` |
| `search_dog.json` | Søk på «dog» (5 av 13 treff) |
| `search_empty.json` | Søk uten treff |
| `search_missing_joke.json` | Søk der første vits mangler feltet `joke` |

## Begrensninger

- **Sortering gjelder bare siden du ser på.** API-et sorterer ikke, så A–Å og «kortest først» sorterer de opptil 30 vitsene på gjeldende side, ikke alle treffene.
- **API-et skiller ikke setup og punchline.** Appen deler ved første «?». Vitser uten «?» vises med hele teksten som setup og ingen punchline.
- **Lite data per vits.** API-et gir bare ID og tekst, så antall ord regnes ut i appen.
- **Ett kall om gangen.** Nye kall ignoreres mens et kall pågår.


## Arkitektur
![Arkitektur](arkitektur/Arkitektur.png)

![Dataflyt for et søk](arkitektur/sekvensdiagra.png)


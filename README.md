# navn TBD
Finn et passende navn til appen.

En enkel Qt 6 / QML-app som henter en tilfeldig dad joke fra
[icanhazdadjoke.com](https://icanhazdadjoke.com/api) og viser den. Trykk «Ny vits» for en ny.

## Arkitektur

```
Main.qml  →  JokeController  →  JokeService  →  ApiClient  →  icanhazdadjoke.com
 (QML)       (QML-singleton)    (URL + parse)   (QNAM, feil)
```

- `src/api/apiclient.*` – eier `QNetworkAccessManager`, sender GET med `Accept: application/json`,
  timeout på 10 s, én forespørsel om gangen, og gjør nettverks-/HTTP-/JSON-feil om til meldinger.
- `src/api/jokeservice.*` – kjenner API-et: URL og `parse()` av feltet `joke` (statisk, kan testes uten nett).
- `src/core/jokecontroller.*` – `QML_SINGLETON` med `joke`, `loading`, `errorMessage` og `refresh()`.
- `qml/Main.qml` – viser vitsen, lasteindikator, feilmelding og lys/mørk modus. Ingen nettverk eller JSON i QML.

## Bygg

Krever Qt 6.10+ (Quick, Network) og CMake 3.16+.

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=<sti til Qt>
cmake --build build
```

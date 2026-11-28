| # | Test | Slik gjør du det | Forventet resultat | Resultat |
|---|------|------------------|--------------------|----------|
| 1 | Henter og viser data | Start appen og søk på «dog» | Kortet viser en vits; listen viser treff; statistikken viser antall treff og sider | Bestått |
| 2 | Oppdateres ved nye data | Trykk «Ny vits», så «Neste» i søket | Teksten byttes og punchlinen skjules; ny side i listen; «Side 2 av …» | Ikke testet |
| 3 | Interaksjonene virker | Sorter A–Å, velg 10 per side, klikk på en vits, bytt fane, trykk «Punchline» | Listen sorteres; 10 rader; detaljpanelet viser riktig vits; visningen byttes; punchlinen vises under setup | Ikke testet |
| 4 | Mislykket nettverkskall | Skru av nettet og trykk «Oppdater» | Rød melding «Fikk ikke kontakt med tjenesten: …», ingen krasj; knappen virker igjen etterpå | Ikke testet |
| 5 | Ugyldige eller manglende data | Pek URL-en midlertidig mot `https://httpbin.org/html`, og kjør `parseSearch()` på en fil der en vits mangler `joke` | Meldingen «Tjenesten svarte med data appen ikke forstår.»; vitsen uten tekst hoppes over; ingen krasj | Ikke testet |
| 6 | Tomt datasett | Søk på «qwxzy» | «Ingen vitser funnet for «qwxzy»» | Ikke testet |
| 7 | Gjentatte kall | Dobbeltklikk raskt på søkeknappen | Bare ett kall sendes; knappen er av mens appen laster | Ikke testet |
| 8 | API-begrensning | Pek URL-en midlertidig mot `https://httpbin.org/status/429` | Meldingen «For mange forespørsler» | Ikke testet |

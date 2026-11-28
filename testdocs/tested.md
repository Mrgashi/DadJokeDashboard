| # | Test | Forventet resultat | Resultat |
|---|------|--------------------|----------|
| 1 | Henter og viser data | Kortet viser en vits; listen viser treff; statistikken viser antall treff og sider | Bestått ![Diagram](./images/test1.png)|
| 2 | Oppdateres ved nye data | Trykk «Ny vits», så «Neste» i søket |  Bestått ![Diagram](./images/test2.png) |
| 3 | Interaksjonene virker | Listen sorteres; 10 rader; detaljpanelet viser riktig vits; visningen byttes; punchlinen vises under setup | Bestått ![Diagram](./images/test3.png) |
| 4 | Mislykket nettverkskall | Rød melding «Fikk ikke kontakt med tjenesten: …», ingen krasj; knappen virker igjen etterpå | Bestått ![Diagram](./images/test4.png) |
| 5 | Ugyldige eller manglende data | Meldingen «Tjenesten svarte med data appen ikke forstår.»; vitsen uten tekst hoppes over; ingen krasj | Bestått ![Diagram](./images/test5.png) |
| 6 | Tomt datasett |  «Ingen vitser funnet for «awdawdadawda»» | Bestått![Diagram](./images/test6.png)|
| 7 | Gjentatte kall | Bare ett kall sendes; knappen er av mens appen laster | Best[tt]|
| 8 | API-begrensning |  Meldingen «For mange forespørsler» | Bestått ![Diagram](./images/test8.png)|

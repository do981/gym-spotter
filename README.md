# Gym Spotter - Tier 2

## Concept
Een smart gym-spotter en progressive overload coach. Het apparaat telt je reps
met een ultrasone sensor, controleert met een tilt switch of je het gewicht vlak
houdt en laat je via een potentiometer het gewicht instellen (10-100 kg). Een
RGB LED en buzzer geven direct feedback tijdens de set. Node-RED berekent live
statistieken en toont ze op een dashboard dat je vanop afstand kunt lezen, zodat
je ziet wanneer je vorm verslechtert en hoe je set verloopt.dit apparaat heb ik gemaakt voor wie
alleen traint en geen spotter of coach heeft.

## Tier
**Tier 2**
-  Minstens 2 sensoren (ultrasoon, tilt switch, potentiometer)
-  Output die reageert op de data (RGB LED, buzzer)
- Seriele communicatie Arduino -> Node-RED
- Regex-validatie, foute berichten worden genegeerd
-  Grafiek en gauge
-  Minstens 2 live statistieken
-  Alarm op het dashboard (notificatie bij slechte vorm)
-  Ruwe waarde (0-1023) naast de omgerekende waarde (kg), met uitleg
-  Code met functies en commentaar
-  Minstens 3 inputs, waarvan 1 nieuw (tilt switch, drukknop)
-  Twee-weg communicatie (2 sliders, 2 reset-knoppen)
-  Drempels instelbaar vanaf het dashboard
- Rijkere statistieken met reset-knop
-  Dashboard over 2 tabs
-  Eigen HTML/CSS in template-nodes

## Hardware
| Onderdeel | Arduino-pin | Functie |
| HC-SR04 ultrasoon | 9 (Trig), 10 (Echo) | afstand, rep-detectie |
| Tilt switch | 2 | vorm: 0 = recht, 1 = scheef |
| Potentiometer | A0 | gewicht instellen |
| Drukknop | 4 | nieuwe set starten |
| RGB LED | 5, 6, 7 (via 220 ohm) | groen = goede vorm, rood = slechte vorm |
| Actieve buzzer | 8 | piep per rep en reset rep|

Wiring diagram en foto's staan in `/docs`.
Ik heb voor mijn wiring diagram Tinkercard gebruikt maar ik vond "de tilt ball switch" daar niet tussen dus ik heb iets gebruikt dat daarop lijkt want het is toch maar om een beeld te krijgen waaar het vast zit dacht ik.

## Communicatieformaat
**Arduino -> Node-RED** (een regel per 100 ms):

`D:230;T:0;P:512;W:55;R:3`

| Veld | Betekenis |
| D | afstand in mm |
| T | tilt (0 of 1) |
| P | ruwe potmeterwaarde (0-1023) |
| W | gewicht in kg |
| R | aantal reps |

**Node-RED -> Arduino** (elk commando eindigt op een newline):

| Commando | Effect |
|---|---|
| `L:<mm>` | onderste drempel van een rep |
| `H:<mm>` | bovenste drempel van een rep |
| `RESET` | reps terug naar 0 |

Node-RED valideert elke regel met de regex
`^D:(\d{1,4});T:([01]);P:(\d{1,4});W:(\d{1,3});R:(\d{1,4})$`.
Past een bericht er niet in, dan wordt het genegeerd.

## Omrekeningen
- **Afstand:** geluid reist ongeveer 343 m/s. mm = duur (us) x 343 / 2000
  (gedeeld door 2 omdat het geluid heen en terug gaat). Metingen zonder echo of
  buiten 20-4000 mm worden genegeerd.
- **Potentiometer:** de 10-bit ADC zet 0-5 V om naar 0-1023 (1024 stappen, ongeveer
  4,9 mV per stap). Met `map()` reken ik dat lineair om naar 10-100 kg.
- **Rep-detectie:** een rep telt als de afstand eerst boven de bovenste drempel
  komt en daarna onder de onderste drempel zakt.

## Live statistieken
| Statistiek | Waarom nuttig |
| Min, max en gemiddelde van de laatste 50 metingen (rolling average) | toont hoe diep en hoog je beweegt en hoe constant je bent |
| Aantal vorm-fouten met tijdstip van de laatste | toont hoe vaak en wanneer je vorm slecht werd |
| Reps | totaal van de set |
| Alarm bij slechte vorm | je merkt meteen dat het gewicht scheef hangt |

Twee reset-knoppen: een voor de reps, een voor de statistieken.

## Hoe te runnen
1. Upload `C:\Users\r1121426\gym-spotter\arduino\7sketch` met de Arduino IDE. Er zijn
   geen extra libraries nodig.
2. Sluit de Serial Monitor (die bezet de poort).
3. Installeer in Node-RED: `node-red-dashboard` en `node-red-node-serialport`.
4. Importeer `node-red/flows.json` en stel in beide serial-nodes de juiste COM-poort
   in (bij mij `[COM3]`, baudrate 9600).
5. Deploy en open `http://localhost:1880/ui`.


## mijn reflectie
Mijn plan was om iets te maken dat je tijdens het sporten kunt gebruiken, omdat ik zelf graag train. Ik raak tijdens een set vaak de tel kwijt en neem soms een foute houding aan. Het apparaat moest daarom mijn reps tellen en laten zien of ik de beweging goed uitvoer. Dat is gelukt: het telt reps, waarschuwt bij een scheve houding en toont alles live op een dashboard.

Onderweg kreeg ik een paar problemen. Mijn ultrasone sensor bleef eerst 0 tonen in de Serial Monitor, omdat er geen echo terugkwam. Ik haalde de sensor uit het breadboard en verbond hem rechtstreeks met de Arduino. Later zag ik widgets niet op het dashboard omdat ik twee groepen met dezelfde naam had. Ik had ook per ongeluk een tweede Git-repo gemaakt in een submap, waardoor ik alles moest overzetten.

Mijn grootste probleem was dat ik de Arduino niet kende. Ik begon meteen met een AI-assistent die me zei wat ik moest doen, maar zonder de basis te begrijpen liep ik snel vast. Daarom bekeek ik YouTube-video's over elk onderdeel, en daarna ging alles veel soepeler.

Het grootste deel heb ik pas in de laatste dagen gebouwd, dus mijn commits staan dicht bij elkaar. De volgende keer begin ik eerder, commit ik elke week en begrijp ik eerst de onderdelen voordat ik iets aansluit.

Bronnen en tools: Claude (AI) om mijn idee verder uit te werken en bij het debuggen, de Node-RED-flow en de CSS, plus YouTube-video's over de onderdelen en de Arduino-referentie.

## Bronnen en AI
- Claude (AI-assistent): gebruikt om mijn idee uit te werken, bij het debuggen
  van de bedrading en code, bij het opzetten van de Node-RED-flow en voor de
  CSS van het dashboard. Alle onderdelen zijn door mij zelf aangesloten en getest.
- Youtube videos.
# gym-spotter,Tier 2

## Concept
Een smart gym-spotter en progressive overload coach. Het apparaat telt het aantal
reps in een set en meet of je vorm goed blijft. Een ultrasone sensor meet de
beweging van het gewicht, een tilt switch detecteert of je scheef gaat hangen, en
een potentiometer stelt het gewicht in (10-100 kg). Een RGB LED en buzzer geven
direct feedback. Node-RED berekent live statistieken en toont op het dashboard
wanneer een set te makkelijk is, zodat het gewicht omhoog kan.


## Hardware
- HC-SR04 ultrasone sensor (afstand in mm)
- Tilt switch (vorm: 0 = recht, 1 = scheef)
- Potentiometer (gewicht instellen)
- RGB LED (groen = goede vorm, rood = slechte vorm)
- Actieve buzzer (piep per rep)
- Drukknop(pin 4):start nieuwe set en reset de reps

## Seriele berichten (Arduino -> Node-RED)
Een regel om de 100 ms:

`D:230;T:0;P:512;W:55;R:3`



| D | afstand in mm |
| T | tilt (0 of 1) |
| P | ruwe potmeterwaarde (0-1023) |
| W | gewicht in kg |
| R | aantal reps |

## Omrekeningen
- **Afstand:** geluid reist ongeveer 343 m/s. mm = duur (µs) x 343 / 2000
  (gedeeld door 2 omdat het geluid heen en terug gaat). Metingen buiten
  20-4000 mm of zonder echo worden genegeerd.
- **Potentiometer:** de 10-bit ADC van de Arduino zet 0-5 V om naar 0-1023
  (1024 stappen, ongeveer 4,9 mV per stap). Met `map()` reken ik dat lineair om
  naar 10-100 kg.
- **Rep-detectie:** een rep telt als de afstand eerst boven `highMm` komt en
  daarna onder `lowMm` zakt.

## Code
De sketch gebruikt functies en `millis()` in plaats van `delay()`, zodat meten,
LED, buzzer en seriele communicatie elkaar niet blokkeren.

## Live statistieken
Nog te doen.

## Hoe te runnen
Nog te doen (libraries, COM-poort, Node-RED nodes).

## Proces en reflectie
Nog te doen.

## Bronnen en AI
- Claude (AI-assistent) gebruikt voor het uitwerken van het idee, debuggen en
  uitleg van de omrekeningen. Alle onderdelen zijn door mij zelf aangesloten en
  getest.
  -










## mijn reflectie
Mijn plan was om iets te maken dat je tijdens het sporten kunt gebruiken, omdat ik zelf graag train. Ik raak tijdens een set vaak de tel kwijt en neem soms een foute houding aan. Het apparaat moest daarom mijn reps tellen en laten zien of ik de beweging goed uitvoer. Dat is gelukt: het telt reps, waarschuwt bij een scheve houding en toont alles live op een dashboard.

Onderweg kreeg ik een paar problemen. Mijn ultrasone sensor bleef eerst 0 tonen in de Serial Monitor, omdat er geen echo terugkwam. Ik haalde de sensor uit het breadboard en verbond hem rechtstreeks met de Arduino. Later zag ik widgets niet op het dashboard omdat ik twee groepen met dezelfde naam had. Ik had ook per ongeluk een tweede Git-repo gemaakt in een submap, waardoor ik alles moest overzetten.

Mijn grootste probleem was dat ik de Arduino niet kende. Ik begon meteen met een AI-assistent die me zei wat ik moest doen, maar zonder de basis te begrijpen liep ik snel vast. Daarom bekeek ik YouTube-video's over elk onderdeel, en daarna ging alles veel soepeler.

Het grootste deel heb ik pas in de laatste dagen gebouwd, dus mijn commits staan dicht bij elkaar. De volgende keer begin ik eerder, commit ik elke week en begrijp ik eerst de onderdelen voordat ik iets aansluit.

Bronnen en tools: Claude (AI) om mijn idee verder uit te werken en bij het debuggen, de Node-RED-flow en de CSS, plus YouTube-video's over de onderdelen en de Arduino-referentie.
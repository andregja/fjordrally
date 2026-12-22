# Fjordrally

*A Norwegian-themed kart racer for RetroPie and Linux, for 1–4 players. Plain C and SDL2 with no asset files: all graphics, music and sound are generated in code. The in-game text is in Norwegian.*

**[▶ Spill i nettleseren / Play in your browser](https://andregja.github.io/fjordrally/)**

![Fjordrunden](docs/fjordrunden.png)

| Høyfjellet | Bryggekanten | Delt skjerm |
|---|---|---|
| ![](docs/hoyfjellet.png) | ![](docs/bryggekanten.png) | ![](docs/delt-skjerm.png) |

Et originalt kartspill med åtte sjåfører (elg, lunde, rev, bjørn, sel, ulv, troll og ugle), fire baner, ni gjenstander, turbo, sladding, cup, tidskjøring og delt skjerm.

## Installere på RetroPie

Testet på Raspberry Pi 4 med RetroPie på Raspbian Buster. Krever `gcc`, `make` og `libsdl2-dev`.

```sh
git clone https://github.com/andregja/fjordrally.git ~/fjordrally
cd ~/fjordrally
./install.sh
```

Start EmulationStation på nytt. Spillet ligger under **Ports**. Mangler Ports i menyen, legger skriptet det til i `/etc/emulationstation/es_systems.cfg` og tar vare på originalen som `es_systems.cfg.foer-fjordrally`.

## Kjøre på PC

```sh
make && ./fjordrally --window
```

## Kjøre i nettleseren

```sh
make web-docker   # eller "make web" hvis du har emscripten installert
python3 -m http.server -d dist
```

Åpne deretter <http://localhost:8000>. Nettversjonen støtter tastatur, kontroller og touch. Rekorder lagres i nettleseren.

## Kontroller

| Xbox-kontroller | Tastatur | Funksjon |
|---|---|---|
| Venstre stikke / styrekryss | Piltaster | Styre |
| A | Pil opp | Gass |
| X | Pil ned | Brems / rygg |
| B | Mellomrom | Bruk gjenstand |
| RB | X | Hopp og sladd |
| LB / Y | C | Turbo (hold inne) |
| Start | Enter | Pause |
| Start + Select | Enter + Esc | Avslutt |

På RetroPie brukes knappeoppsettet du allerede har valgt i EmulationStation.

## Koden

| Fil | Innhold |
|---|---|
| `main.c` | Fysikk, AI, gjenstander, tegning og menyer |
| `track.h` | Baner, bakgrunner og pynt |
| `sprites.h` | Figurer og gjenstander |
| `gfx.h` | Font og en liten raytracer som lager sprites ved oppstart |
| `audio.h` | Synth, musikk og lydeffekter |
| `input.h` | Tastatur og kontrollere |

`./fjordrally --test <mappe>` kjører alle banene uten skjerm og lagrer bilder i en mappe som finnes fra før.

## Lisens

[MIT](LICENSE)

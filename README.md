# Autonomous Solar Garden Controller

An ESP32 (LILYGO T-Display) controller that waters two plant zones on solar and battery power. Built by the electrical subgroup of the Autonomous Garden project at Scientists for a Sustainable World (SSW), Brown University.

**Status:** early. The firmware is written; the circuit has not been built or tested yet.

## What the firmware does

- Reads two capacitive soil moisture sensors, powering them only during the reading
- Starts watering below 35% moisture and stops at 55%
- Pumps in 5 second bursts, then waits for the water to soak in
- Limits each pump to 60 seconds per day, saved to flash so a reset doesn't clear it
- Skips a zone if its reading looks broken
- Won't pump if the battery is under 3.6 V
- Shows moisture and battery on the screen, then deep sleeps
- The right button wakes the screen without triggering an early watering

## Repo layout

```
AutonomousGarden/
├── firmware/
│   └── AutonomousGarden/        Arduino sketch (folder name must match the .ino)
├── hardware/
│   ├── bom.csv                  Electrical bill of materials
│   ├── pinout.md                GPIO map and wiring notes
│   ├── power-budget.md          Current draw, battery and solar sizing
│   └── schematics/              KiCad / Fritzing files and exported PDFs
├── design/
│   ├── system-block-diagram.md  Block diagram (Mermaid) and design decisions
│   └── mechanical-interface.md  What the electrical side needs from the mechanical subgroup
├── testing/
│   ├── experimental-plan.md     Test plan for the electronics and the garden trial
│   ├── calibration/             Soil sensor calibration logs
│   └── data/                    Raw test data
├── docs/
│   ├── project-notes.md         Project context, subgroups, schedule
│   ├── open-questions.md        Unresolved electrical issues
│   └── references.md            Links and reading
├── platformio.ini               Build config for VS Code + PlatformIO
└── .vscode/                     Recommended extensions and editor settings
```

## Quick start (VS Code)

1. Install VS Code and the **PlatformIO IDE** extension (it is listed in `.vscode/extensions.json`, so VS Code will offer it).
2. Open this folder in VS Code.
3. Plug in the T-Display and use the PlatformIO toolbar to **Build**, **Upload** and **Serial Monitor**, or from a terminal:

```
pio run
pio run -t upload
pio device monitor
```

If you want the Arduino IDE, see [`firmware/README.md`](firmware/README.md).

## Firmware settings

At the top of `firmware/AutonomousGarden/AutonomousGarden.ino`:

| Setting | Meaning |
| --- | --- |
| `DEMO_MODE` | `1` makes all waits 60x shorter. Set to `0` for real use. |
| `SHOW_ON_TIMER_WAKE` | `0` keeps the screen off on timer wakes to save power. |
| `USB_TEST` | `1` only when on USB with no battery. Leave at `0` otherwise. |
| `calDry` / `calWet` | Placeholder raw readings until the sensors are calibrated. |

## Planned hardware

LILYGO T-Display, 5 V 5 W solar panel, TP4056 charger, 3.7 V 3000 mAh LiPo, MCP1700 3.3 V regulator, capacitive soil sensors, pumps and MOSFET switches. Details in [`hardware/`](hardware/).

## To do

- [ ] Breadboard the circuit and test the code on it
- [ ] Calibrate the sensors (log in `testing/calibration/`)
- [ ] Choose logic-level MOSFETs that work from 3.3 V, and add flyback diodes on the pumps
- [ ] Check the regulator can handle the board's current draw
- [ ] Measure current while asleep, sensing and pumping (fill in `hardware/power-budget.md`)
- [ ] Draw the schematic in KiCad (save in `hardware/schematics/`)
- [ ] Work through [`docs/open-questions.md`](docs/open-questions.md)

# Schematics

Put circuit drawings here, along with an exported PDF of each so people can read them without installing the tool.

## Suggested files

| File | What it is |
| --- | --- |
| `autonomous_garden_basic_v1.fzz` | Fritzing breadboard / schematic from the first revision |
| `autonomous_garden.kicad_sch` + project files | Proper schematic (listed as a to-do) |
| `autonomous_garden_v1.pdf` | PDF export of the current schematic |

## Naming

Version the files (`_v1`, `_v2`) and keep older versions until the new one is tested.

## Revision notes

Write a line here each time the circuit changes and why.

| Version | Change | Why |
| --- | --- | --- |
| v1 | Baseline from the original GitHub example, with ESP32 and solar charging | Starting point |
| v2 (planned) | LiPo + TP4056 replace AA holder; optocouplers and relay removed; MCP1700 regulator and decoupling capacitors added | Simpler power delivery, fewer parts |

## Safety notes to draw in

- Flyback diode across each pump
- Decoupling capacitors on the main rails
- Weather protection for anything outdoors (coordinate with the mechanical subgroup)

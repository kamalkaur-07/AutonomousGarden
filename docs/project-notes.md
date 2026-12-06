# Project notes

Background from the SSW project document. Contact details and member phone numbers are intentionally left out because this repo is public.

## The project

Build a garden bed that waters and takes care of itself, as a prototype for other gardens on campus.

- Soil moisture sensing with an Arduino-style controller
- Rainwater harvesting (legality to be checked)
- Possible collaboration with the UEL
- Long-term project: planning now, building in spring
- Reference build: `github.com/Lumics/Plantwatery`

## Trial plant

Marigold. The project first planned dahlia/zinnia and switched to marigold because it grows faster, which suits a short trial. Marigolds like 6 to 8 hours of full sun.

## Subgroups

| Subgroup | Scope |
| --- | --- |
| Mechanical | CAD and 3D-printed enclosures, pumps, tubing, drip rings, reservoir, bed layout |
| **Electrical / CompSci (this repo)** | Sensor controls, pump control, code, circuit simulation, solar power, test plan |
| Environmental | Plants, soil, pots, site and placement, project presentation |

## Electrical subgroup responsibilities

- Research and finalize circuit components
- Understand how the soil moisture sensor works, and test it
- Control the pumps autonomously
- Finalize and edit the code for our hardware
- Simulate the circuit before building it
- Build the circuit
- Write the experimental plan
- Research solar radiation in Rhode Island and how much energy the system captures and stores

## Why the original GitHub code was changed

The example code targets a basic microcontroller. This project uses the LILYGO ESP32 T-Display, so the code needed:

- Display driver commands for the T-Display screen
- Power-gating of the soil sensors (constant power slowly corrodes the sensor traces and drains the battery)
- A MOSFET stage for the pumps, since the 3.3 V ESP32 output can only supply a tiny current
- A deep sleep routine so the system can run continuously on solar and battery

## Circuit revisions in progress

- AA battery holder replaced by a flat rechargeable 3.7 V 3000 mAh LiPo
- LiPo charged by a TP4056 USB-C module from a 5 W outdoor panel
- Optical relays and optocouplers removed; the MOSFET handles pump switching
- MCP1700 3.3 V regulator added for the ESP32 and sensors
- Decoupling capacitors across the main rails for pump start-up spikes

## Weekly schedule (from the project document)

| Week | Goals |
| --- | --- |
| 1 | Finalize the materials list; create a system block diagram |
| 2 | Finalize the BOM (9 V version edits); update Arduino code; simulate in Tinkercad; start presentation and location; list parts to CAD and print |
| 3 | Finalize the BOM; update code for the specific flower; simulate circuit |
| 4 | Update on BOM order and code; simulate in Tinkercad or Fritzing; prep the test experiment |
| 5 | Finalize experimental plan and materials; finalize pitch presentation; find permission to test plant growth for a month (UEL greenhouse?) |

The project timeline pauses for finals and winter break; this schedule has not been updated since the fall, so re-date it when meetings resume.

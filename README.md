# Autonomous Solar Garden Controller

An ESP32 (LILYGO T-Display) program to water two plant zones on solar and battery power.
I'm building this with Scientists for a Sustainable World at Brown.

**Status:** early. The code is written, but I haven't built or tested the hardware yet.

## What the code does

- Reads two capacitive soil moisture sensors, powering them only during the reading
- Starts watering below 35% moisture and stops at 55%
- Pumps in 5 second bursts, then waits for the water to soak in
- Limits each pump to 60 seconds per day, saved to flash so a reset doesn't clear it
- Skips a zone if its reading looks broken
- Won't pump if the battery is under 3.6 V
- Shows moisture and battery on the screen, then deep sleeps
- The right button wakes the screen without triggering an early watering

## Pins

| Part | GPIO |
|---|---|
| Soil sensors (zone 1, zone 2) | 32, 33 |
| Pump switches (zone 1, zone 2) | 26, 27 |
| Sensor power | 25 |
| Battery voltage (2:1 divider) | 36 |
| Button (on board) | 35 |
| Backlight (on board) | 4 |

## Planned hardware

LILYGO T-Display, 5 V 5 W solar panel, TP4056 charger, 3.7 V 3000 mAh LiPo,
MCP1700 3.3 V regulator, capacitive soil sensors, pumps and MOSFET switches.

## Running it

1. Install the Arduino IDE, the ESP32 board package and the TFT_eSPI library.
2. In the library's `User_Setup_Select.h`, comment out the default setup and enable `Setup25_TTGO_T_Display.h`.
3. Open `AutonomousGarden.ino`, choose "ESP32 Dev Module" and upload.

Settings at the top of the file:

- `DEMO_MODE`: 1 makes the waits 60x shorter. Set to 0 for real use.
- `USB_TEST`: set to 1 only when testing on USB with no battery. Leave at 0 otherwise.
- `calDry` / `calWet`: placeholder values until the sensors are calibrated.

## To do

- [ ] Breadboard the circuit and test the code on it
- [ ] Calibrate the sensors
- [ ] Choose logic level MOSFETs that work from 3.3 V, and add flyback diodes on the pumps
- [ ] Check the regulator can handle the board's current draw
- [ ] Measure current while asleep, sensing and pumping
- [ ] Draw the schematic in KiCad

I used Claude to help review the code and fix bugs.

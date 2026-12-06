# Pinout

Matches the constants at the top of `firmware/AutonomousGarden/AutonomousGarden.ino`.

| Function | GPIO | Direction | Notes |
| --- | --- | --- | --- |
| Soil sensor, zone 1 | 32 | ADC input | Capacitive sensor analog out |
| Soil sensor, zone 2 | 33 | ADC input | Capacitive sensor analog out |
| Pump switch, zone 1 | 26 | Output | Drives MOSFET gate |
| Pump switch, zone 2 | 27 | Output | Drives MOSFET gate |
| Sensor power | 25 | Output | Power-gates both sensors so they are only on while reading |
| Battery voltage | 36 | ADC input | Through a resistor divider (`BAT_DIV_RATIO` in code) |
| Right button | 35 | Input | On-board; also the deep-sleep wake source (EXT0) |
| Backlight | 4 | Output | On-board |

## Power path

```
Solar panel (5 V) -> TP4056 -> LiPo 3.7 V 3000 mAh -> MCP1700 3.3 V -> ESP32 + sensors
                                          |
                                          +-> MOSFET switches -> pumps
```

## Why the sensors are power-gated

Leaving a capacitive sensor powered all the time can corrode its traces and wastes battery. The code switches GPIO 25 on for roughly 200 ms to take a reading, then off again.

## Why the pumps go through MOSFETs

The ESP32 outputs 3.3 V at only a few milliamps. A pump needs far more current, so each pump is switched by a MOSFET controlled from the GPIO pin.

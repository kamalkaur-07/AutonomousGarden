# Firmware

Sketch: `AutonomousGarden/AutonomousGarden.ino`

The sketch lives in a folder with the same name as the `.ino` file because the Arduino IDE requires that. PlatformIO reads it from the same place (`src_dir` in `platformio.ini`).

## Option A: VS Code + PlatformIO (recommended)

Open the repo root in VS Code with the PlatformIO IDE extension. `platformio.ini` pulls in `TFT_eSPI` and passes the T-Display screen settings as build flags, so you do not need to edit anything inside the library folder.

```
pio run               # build
pio run -t upload     # flash
pio device monitor    # serial output at 115200
```

## Option B: Arduino IDE

1. Install the ESP32 board package and the `TFT_eSPI` library.
2. In the library's `User_Setup_Select.h`, comment out the default setup and enable `Setup25_TTGO_T_Display.h`.
3. Open `firmware/AutonomousGarden/AutonomousGarden.ino`, choose **ESP32 Dev Module**, and upload.

## How a wake cycle works

Everything runs in `setup()` because waking from deep sleep restarts the program.

1. Pumps, sensor power and backlight are forced off first.
2. The wake cause decides what happens: a cold boot waits one soak period before watering, a timer wake runs a check, and a button press only shows the screen.
3. The battery is read; below `BAT_LOCKOUT_MV` the pumps and screen stay off.
4. Sensors are powered, read (median of 9 samples), then powered down.
5. Each zone uses on/off thresholds (35% / 55%) so the pump does not chatter.
6. Pump time is added and saved to flash **before** the pump runs, so a brownout cannot erase the daily limit.
7. The board holds its outputs low and deep sleeps until the next check.

## Things to change before real use

- Set `DEMO_MODE` to `0`.
- Replace `calDry` and `calWet` with measured values (see `testing/calibration/`).
- Re-check `BAT_DIV_RATIO` against the real divider resistors (see `docs/open-questions.md`).

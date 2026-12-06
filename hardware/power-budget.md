# Power budget

Fill this in from multimeter measurements. Nothing here is measured yet; the blanks are the point.

## Measured current

| State | Current (mA) | Duration per cycle | Notes |
| --- | --- | --- | --- |
| Deep sleep (outputs held low) | | rest of the 30 min | Include the battery divider's constant draw |
| Sensor reading (both sensors on) | | about 0.2 s plus sampling | |
| Display on | | 3 s timer wake / 10 s button | Backlight is likely the big one |
| Pump running, one zone | | 5 s per pulse | Measure at low battery too |

## Daily energy

```
daily_energy_Wh = sum over states of (current_A x battery_V x hours_in_state)
```

Use real counts of wake-ups per day from the serial log, not the ideal schedule.

## Battery

- Pack: 3.7 V x 3000 mAh = 11.1 Wh nominal
- Firmware lockout: pumps and screen stop below 3.6 V (`BAT_LOCKOUT_MV`)
- Days of autonomy with no sun = usable Wh / daily_energy_Wh

Usable capacity depends on the cutoff voltage and the pack's discharge curve, so measure rather than assuming the full 11.1 Wh.

## Solar

- Panel: 5 V, 5 W rated (peak, in full sun)
- Rule of thumb from the project notes: size the panel so average daily output exceeds daily consumption by at least 20%
- Expected output depends on Rhode Island sun hours by season and on panel placement and shading. Measure panel output at morning, noon and evening (see `testing/experimental-plan.md`).

## Checks

- [ ] Sleep current measured
- [ ] Pump current measured at full and low battery
- [ ] Regulator peak load checked against its datasheet rating
- [ ] Daily energy estimate compared with panel output in winter, not just summer

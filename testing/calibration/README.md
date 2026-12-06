# Soil sensor calibration

The firmware turns a raw ADC reading into 0 to 100% moisture using two numbers per zone: `calDry` (sensor in dry air) and `calWet` (sensor in water). They are placeholders right now (3000 and 1300).

## Procedure

1. Power the sensor from GPIO 25 as in normal operation.
2. Hold the sensor in open air, away from your hand. Record the median raw reading.
3. Put the sensor into water up to the line marked on the board. Record the median raw reading.
4. Repeat at least 3 times per sensor on different days, because sensors vary.
5. Do the same in the actual soil and pot, at known moisture levels.
6. Log every reading in `calibration-log.csv`.
7. Copy the final numbers into `calDry` and `calWet` in the firmware.

Each sensor gets its own pair of numbers.

## Fault limits

The firmware treats a raw reading below 150 or above 4000 as a broken sensor (unplugged or shorted) and will not pump on it. Check that real readings stay well inside that range.

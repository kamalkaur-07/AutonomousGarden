# Experimental plan (electrical)

Draft 1, subject to change. Error margins still need to be set for the quantitative tests.

## Why soil-moisture-based irrigation

Poorly maintained or inefficient irrigation wastes a large share of water (the project notes cite roughly 30 to 60% from the Healthy Green Spaces Coalition). Watering only when the soil crosses a threshold should cut that. Running the pump on solar power also avoids fossil-fuel electricity (US EIA).

## Objectives and hypotheses

Accurately measure soil moisture and deliver timely, appropriate doses of water to the trial flowers using capacitive sensors.

1. Soil moisture stays within the target range (range still to be defined).
2. Average water use stays below a traditional (timer-based) irrigation setup over 4 weeks.
3. Solar power runs the system with minimal voltage drops.
4. The pump supplies enough water to the soil.
5. The flower shows continuous stem growth over the test period (stem length in cm).

Ideas to fold in: compare against a timer-based system for water and energy; measure plant growth; report battery voltage over serial.

## Hardware tests

Materials: multimeter, computer, MATLAB or Python for graphing.

### Code, microcontroller and MOSFET

1. The sketch compiles and uploads with no errors.
2. With the sensor wired in, serial output reads "dry" in open air and spikes when the sensor is put in water.
3. Compare the ESP32's 3.3 V output with a multimeter reading at the MOSFET input.
4. The MOSFET switches the pump on and off reliably. In sleep, no current should flow to the pump and the multimeter should show only the sleep draw.

### Sensors

1. Check the voltage on each sensor pin with a multimeter.
2. A capacitive sensor reads the change in dielectric as water is present. Set the accuracy target (the draft says +/- 3%) and define it in volts or millivolts.
3. Does placement matter? Test whether the sensor must sit near where water is delivered.
4. Compare repeated readings. Large discrepancies mean recalibrating.
5. Look for noise in the readings and find its cause. Use MATLAB or Python to analyze and reduce it.
6. Measure at increasing moisture levels; readings should rise steadily. Record in `calibration/`.

### Solar panel and charging

1. Set the multimeter to DC. Measure panel output in the morning, at noon and in the evening. A 5 V panel should read about 5 V at midday.
2. Confirm the battery charges through the TP4056 and discharges into the load properly.
3. Add code to monitor voltage drops and warn. If the voltage drops: stop reading and sleep, and consider a larger battery or panel.

Panel sizing reference: average daily output should exceed daily consumption by at least 20%.

### Power supply

1. The supply responds to commands from the GPIO pins and triggers the pump.
2. No short circuits.
3. Stored energy keeps the system running on cloudy days, judged by 4 weeks of operation without battery decline.

### Pump flow rate

1. Time how long the pump takes to fill a cup of known volume through a hole in the pipe.
2. Find the best pipe position and a way to hold it steady.
3. Compute the time per mL and compare with the plant's water need.
4. Repeat with multiple holes and multiple cups. Flow per hole should drop as holes are added.
5. Adjust the pump output and see whether results change.
6. Check the flow is neither too slow nor too fast for the plant.
7. With soil, check that water is distributed evenly.
8. Holes closer to the pump may flow faster. If significant, lengthen holes toward the end of the pipe.

### Pumping method

The team will likely use drip rings instead of a perforated pipe.

1. Chain drip rings together.
2. This simplifies irrigation and avoids uneven flow.
3. Still measure the pump's time to deliver a given volume, as above.
4. Test one drip ring first, then chain them.

### Flower growth monitoring

- Measure stem height from the soil surface and count leaves twice a week.
- Calculate the growth rate from measurements over time and plot it.

## Failure considerations and safety

- Overheating
- Short circuits
- Voltage spikes
- Corrosion (a longer-term issue)
- Weather damage; high summer heat
- Noisy sensor readings. Depending on measured voltage and current, consider diodes and resistors in the wiring.

## To be written

- Methods
- Discussion
- Modifications
- Final testing

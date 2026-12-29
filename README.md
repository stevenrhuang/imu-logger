# IMU Logger v0

Reads an MPU-6050 accelerometer over I²C on an Arduino Uno, straight from the register map.

Arduino Uno · MPU-6050 · I²C

**Status:** in development, December 2026. A step counter runs with the sensor worn on the shin, connected to a laptop by USB. Starting from standing can add a count, and soft walking steps can be missed.

## What works so far

- Reads X, Y and Z in g and prints the magnitude.
- Target sampling rate 100 Hz, measured 99.6 Hz. 
- Counts one leg's steps while jogging in place, with the sensor on that shin. Counted 20 out of 20 in 3 sets, at 167 to 176 steps per minute.

## The signal

Four steps from the second test set, sampled at 99.6 Hz. A step is counted when the reading crosses 1.75 g. The gray areas are the 580 ms after each counted step, when nothing else is counted.

![four counted steps while jogging in place](media/shin-jog-landings.png)

Plots from August, when the loop sampled at 10 Hz.

![rest to running](media/image.png)
![baseline noise](media/image-1.png)
![running to rest](media/image-2.png)

## What broke

See [BUGS.md](BUGS.md).

## Planned

- A shin-worn logger that reports how step impact changes as a runner tires.
- Runs on a battery for a full run.
# IMU Logger v0

Reads an MPU-6050 accelerometer over I²C on an Arduino Uno, straight from the register map.

Arduino Uno · MPU-6050 · I²C

**Status:** in development, November 2026. Reading the sensor and timed sampling work. Step detection is not built yet.

## What works today

- Prints X, Y, Z and the magnitude in g.
- Target sampling rate 100 Hz, measured 99.6 Hz, by counting the samples collected and dividing by the seconds the program had run.

## The signal

Plots from August, when the loop sampled at 10 Hz.

![rest to running](media/image.png)
![baseline noise](media/image-1.png)
![running to rest](media/image-2.png)

## What broke

See [BUGS.md](BUGS.md).

## Planned

A shin-worn impact logger with a post-run report on how the shock of each step drifts as I tire.
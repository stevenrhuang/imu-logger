# IMU Logger v0

Reads an MPU-6050 accelerometer over I²C on an Arduino Uno, straight from the register map.

Arduino Uno · MPU-6050 · I²C

**Status:** in development, November 2026. Reading the sensor and timed sampling work. A first hop counter runs with the board held in hand and still overcounts. Step detection while worn is not built yet.

## What works so far

- Reads X, Y and Z in g and prints the magnitude.
- Target sampling rate 100 Hz, measured 99.6 Hz.

## The signal

Plots from August, when the loop sampled at 10 Hz.

![rest to running](media/image.png)
![baseline noise](media/image-1.png)
![running to rest](media/image-2.png)

## What broke

See [BUGS.md](BUGS.md).

## Planned

A shin-worn logger that reports how step impact changes over a run.
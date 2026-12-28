# IMU Logger v0

Reads an MPU-6050 accelerometer over I²C on an Arduino Uno, straight from the register map.

Arduino Uno · MPU-6050 · I²C

**Status:** in development, December 2026. A step counter runs with the board held in hand. Putting the board down can still add a count. Step detection while worn is not built yet.

## What works so far

- Reads X, Y and Z in g and prints the magnitude.
- Target sampling rate 100 Hz, measured 99.6 Hz. 
- Counts hops with the board held in hand. Counted 20 out of 20 in 5 sets.

## The signal

Start of a hop set, sampled at 99.6 Hz. The push-off crosses 1.75 g without dropping below 0.4 g first, so it is not counted. The three landings after it are counted.

![push-off and three landings](media/push-off-and-landings.png)

Plots from August, when the loop sampled at 10 Hz.

![rest to running](media/image.png)
![baseline noise](media/image-1.png)
![running to rest](media/image-2.png)

## What broke

See [BUGS.md](BUGS.md).

## Planned

- A shin-worn logger that reports how step impact changes as a runner tires.
- Runs on a battery for a full run.
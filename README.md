# IMU Logger

Reads an accelerometer over I²C, straight from the register map. `logger_v0` runs on an Arduino Uno with an MPU-6050. `logger_v1` runs on a Feather RP2040 Adalogger with an LSM6DSO32 and saves to a microSD card.

Arduino Uno · MPU-6050 · Feather RP2040 Adalogger · LSM6DSO32 · microSD · I²C

**Status:** in development, January 2027. `logger_v0` counts steps with the sensor worn on the shin, connected to a laptop by USB. Starting from standing can add a count, and soft walking steps can be missed. `logger_v1` records on the shin with a battery and no laptop. It does not count steps.

Clip: 20 steps of one leg, jogging in place. The count is on screen before and after.

https://github.com/user-attachments/assets/f238ce4b-e8ff-4f6e-9142-65b6bf63e8d1

## What works so far

- Reads X, Y and Z in g and prints the magnitude.
- `logger_v0` samples at a target rate of 100 Hz, measured 99.6 Hz.
- Counts one leg's steps while jogging in place, with the sensor on that shin. Counted 20 out of 20 in 3 sets, at 167 to 176 steps per minute. Counted 300 out of 300 in one continuous set at about 178 steps per minute, checked against video.
- Reads a second accelerometer, an LSM6DSO32 set to ±32 g, from its datasheet with no sensor library (`lsm6dso32_test`). Reads 1.02 g lying flat.
- `logger_v1` saves about 790 readings a second to a microSD card. Recorded about 5 minutes of jogging around a room, worn on the shin on battery power with no laptop. The longest gap between two readings was 34 ms.
- `logger_v1` ran for 4.83 hours on a 400 mAh battery.
- Average landing peak was 4.4, 3.7 and 4.2 g in three sets of 20 steps in place. The strap was taken off and put back on before the third set.

## The rig

The sensor is held just above the ankle with self-adhesive wrap. The Uno is strapped above it, and a USB cable runs to the laptop.

`logger_v1` is held by one elastic strap, with the sensor on the inner side of the shin and the Feather and battery on the outer side.

## The signal

About 5 minutes of jogging around a room, recorded by `logger_v1` with no laptop. The jog runs from about 80 to 375 seconds.

![about five minutes of jogging recorded with no laptop](media/jan01-leg.png)

Four steps from the second test set, sampled at 99.6 Hz. A step is counted when the reading crosses 1.75 g. The gray areas are the 580 ms after each counted step, when nothing else is counted.

![four counted steps while jogging in place](media/shin-jog-landings.png)

Plots from August, when the loop sampled at 10 Hz.

![rest to running](media/image.png)
![baseline noise](media/image-1.png)
![running to rest](media/image-2.png)

## Bugs

See [BUGS.md](BUGS.md).

## Planned

- A shin-worn logger that reports how step impact changes as a runner tires.
- Runs on a battery for a full run.

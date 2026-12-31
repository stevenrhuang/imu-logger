# IMU Logger v0

Reads an MPU-6050 accelerometer over I²C on an Arduino Uno, straight from the register map.

Arduino Uno · MPU-6050 · I²C

**Status:** in development, December 2026. A step counter runs with the sensor worn on the shin, connected to a laptop by USB. Starting from standing can add a count, and soft walking steps can be missed.

Clip: 20 steps of one leg, jogging in place. The count is on screen before and after.

https://github.com/user-attachments/assets/f238ce4b-e8ff-4f6e-9142-65b6bf63e8d1

## What works so far

- Reads X, Y and Z in g and prints the magnitude.
- Target sampling rate 100 Hz, measured 99.6 Hz. 
- Counts one leg's steps while jogging in place, with the sensor on that shin. Counted 20 out of 20 in 3 sets, at 167 to 176 steps per minute. Counted 300 out of 300 in one continuous set at about 178 steps per minute, checked against video.
- Reads a second accelerometer, an LSM6DSO32 set to ±32 g, from its datasheet with no sensor library (`lsm6dso32_test`). Reads 1.02 g lying flat.
- `logger_v1` runs on a Feather board and saves the readings to a microSD card. Recorded on battery power with no laptop connected.

## The rig

The sensor is held just above the ankle with self-adhesive wrap. The Uno is strapped above it, and a USB cable runs to the laptop.

## The signal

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

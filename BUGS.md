# Bugs

## 2026-08-21

1. Printed gyro angles from a tutorial instead of acceleration. The angles drifted with the board still.

## 2026-08-24

1. Mistakenly sampled data at 10 Hz instead of 100 Hz.
2. The line `(Wire.read() << 8 | Wire.read()) / 4096.0` had two problems.
   - C++ doesn't set which `Wire.read()` runs first when both are in one line, so the high and low bytes could have been swapped.
   - The result was never stored in a 16-bit signed variable. Negatives were only right because `int` is 16 bits on the Uno. On a 32-bit board they would have come out wrong.

Fix: read the six bytes into six `uint8_t` variables on separate lines, then joined each pair into an `int16_t` before dividing by 4096.

## 2026-11-30

1. `int hopThreshold = 1.75` stored 1. The count rose with the board at rest. Changed the type to `float`.
2. `duringHop == true` compared instead of assigning. Every sample above the threshold was counted. Changed to `=`.
3. The first sample of a hop was never stored as the peak. One-sample hops printed 0.00. The peak is now stored on any sample above the threshold.
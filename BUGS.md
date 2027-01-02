# Bugs

## 2026-08-24

1. Mistakenly sampled data at 10 Hz instead of 100 Hz.
2. The line `(Wire.read() << 8 | Wire.read()) / 4096.0` had two problems.
   - C++ doesn't set which `Wire.read()` runs first when both are in one line, so the high and low bytes could have been swapped.
   - The result was never stored in a 16-bit signed variable. Negatives were only right because `int` is 16 bits on the Uno. On a 32-bit board they would have come out wrong.

Fix: read the six bytes into six `uint8_t` variables on separate lines, then joined each pair into an `int16_t` before dividing by 4096.

## 2026-12-27

The step counter counted the push-off at the start of a set as a step. Push-offs and landings both crossed 1.75 g, and the smallest landings were no higher than the push-offs, so a higher threshold would have missed real steps.

Fix: a step is only counted after the reading drops to 0.4 g or lower. Retested with 5 sets of 20 hops, and all 5 counted 20.

## 2026-12-28

The step counter missed almost every step with the sensor worn on the shin. It counted 1 of 20 steps jogging in place. The reading only dropped to between 0.34 and 0.89 g before each landing, so the 0.4 g check refused 19 of them.

Fix: removed the 0.4 g check and raised the shortest time between two counted steps from 250 ms to 580 ms. Retested with 3 sets of 20 steps jogging in place, and all 3 counted 20.

## 2027-01-01

Pressing Reset on `logger_v1` sometimes stopped the recording. The file got one line every 4 seconds instead of about 790 a second, and every value was -0.001. Reset restarted the Feather but not the sensor. When it landed in the middle of a read, the sensor kept holding the data line (SDA) low and every read timed out. It happened in 2 of about 20 presses.

Sending exactly 9 clock pulses before `Wire.begin()` was not enough. The sensor got stuck again on the 5th press.

Fix: sent clock pulses only until SDA went high. Retested on a stuck sensor, which started recording again, then with 40 presses of Reset, and none got stuck.
# Part 3: real sensors

The drone from parts 1 and 2 no longer reads its height from the simulation. It gets a barometer and an accelerometer, both of them wrong all the time, and at the end a small Kalman filter. From a video on the [Arnav Verma](https://www.youtube.com/@ArnavVermaBuilds) channel.

`g++ drone.cpp -o drone -lraylib && ./drone` (raylib like in part 1). The blue plate is where the drone thinks it is. Arrow keys fly, T goes to five metres, B switches the barometer off, Esc closes it.

## The steps

| File | What's new | Height error |
|---|---|---|
| `steps/0_base.cpp` | The end of part 2, it still reads the real height | |
| `steps/1_baro.cpp` | Only the barometer | 2.9 m |
| `steps/2_smooth.cpp` | 5 % of every new reading | 11 cm, but goes to 5.9 m when it should go to 5 |
| `steps/3_accel.cpp` | Only the accelerometer | on the ground after 6 s |
| `steps/4_both.cpp` | Both, with numbers picked by hand | 8 cm |
| `steps/5_kalman.cpp` | Kalman filter, also finds the error of the accelerometer (same as `drone.cpp`) | 6 cm |

Average of eight runs each. With the barometer switched off, step 4 is on the ground within 5 seconds. Step 5 is 24 cm off after 5 seconds, 53 cm after 10 and 1.6 m after 20.

## What it leaves out

The drone still knows exactly how it's leaning. A real one has to work that out from the gyro and the accelerometer. A real barometer also drifts slowly, this one is only noisy. The sizes of the errors are numbers I picked, only the offset of the accelerometer (0.2 m/s²) is like in the datasheets.

MIT licence.

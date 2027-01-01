# A drone simulator from scratch, in about 100 lines of C++

The code from my videos "Simulating a Drone From Scratch in C++", parts 1 and 2. In part 3 the drone gets real sensors and a Kalman filter, that code is in [`part3/`](part3). raylib only opens the window and draws; all the physics and the PID controller are in `drone.cpp`.

## Run it (Ubuntu)

1. Get raylib from https://github.com/raysan5/raylib/releases (the video uses 6.2, `linux_amd64`), unpack it, then copy `lib/*` to `/usr/local/lib`, `include/*` to `/usr/local/include`, and run `sudo ldconfig`.
2. `g++ drone.cpp -o drone -lraylib && ./drone`

Arrow keys fly, space kicks the drone, B weakens the battery by 15 %, Esc closes it.

`stages/` holds the program as it is at each run in the videos, crashes included: 1 to 3 are part 1, 4 to 9 are part 2.

## What it leaves out

No wind, no spinning left or right (yaw), a fixed 1 kg weight, and it always knows exactly how it is tilted. A real drone has to estimate that from noisy sensors.

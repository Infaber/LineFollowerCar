# LineFollowerCar

An ESP32 robot follows a line by adjusting the speed of two motors. A nine-sensor infrared array measures the line position. A PID controller turns the offset from the centre into a steering correction.

**C++ · ESP32 DOIT DevKit V1 · Arduino · PlatformIO · Pololu QTRSensors**

## How the car steers

The [main loop](src/main.cpp) handles the Wi-Fi controls and stops both motors when driving is disabled. While running, it reads the line position, computes a correction and sends it to the motor controller.

| Stage | What to inspect |
| --- | --- |
| [Sensor](include/IRSensor.hpp) | The centre of the array corresponds to position 4000. |
| [PID](src/PID.cpp) | Error is measured position minus target. The integral is bounded and elapsed time is measured in seconds. |
| [Motor controller](src/MotorController.cpp) | Limit the turn, add it to the left motor and subtract it from the right. Clamp each output independently. |
| [Motor driver](src/Drive.cpp) | The sign determines direction and the magnitude sets PWM. |

## A repeatable steering check

The [desktop example](examples/steering.cpp) isolates the proportional term with a gain of 0.1. It uses a base speed of 130, a turn limit of 225 and a motor limit of 255. These are test inputs. The firmware uses its own PID gains.

| Position | Raw correction | Left command | Right command |
| ---: | ---: | ---: | ---: |
| 4000 | 0 | 130 | 130 |
| 4200 | 20 | 150 | 110 |
| 3800 | -20 | 110 | 150 |
| 8000 | 400 | 255 | -95 |

The last row exercises both limits. The turn is capped at 225, so the left command reaches 355 before clipping at 255. The right command is 130 − 225 = −95, which requests reverse motion.

Run from the repository root with a C++11 compiler. The test runtime captures motor commands in memory. The example checks all four rows and then verifies that both outputs return to zero on stop.

```sh
g++ -std=c++11 -DUNIT_TEST -Iinclude -Itest/stubs \
  src/PID.cpp src/MotorController.cpp src/UnitTestRuntime.cpp \
  examples/steering.cpp -o steering-check
./steering-check
```

## PlatformIO tests and firmware

The [native configuration](platformio.ini) selects 23 test cases across [PID state and timing](test/test_pid/test_pid.cpp), [motor limits](test/test_motor/test_motor.cpp) and [loop behaviour](test/test_loop/test_loop.cpp). The loop tests use an [extracted control step](include/LoopLogic.hpp) with simulated inputs. They do not cover the physical sensors, Wi-Fi or the complete firmware loop.

```sh
pio test -e native
pio run -e esp32doit-devkit-v1
```

The second command builds the firmware. Sensor calibration is triggered from the Wi-Fi interface after startup. The serial monitor uses 115200 baud.

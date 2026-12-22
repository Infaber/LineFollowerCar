// Replay a known offset without a physical board. Build with -DUNIT_TEST.
#include "MotorController.hpp"
#include "PID.hpp"
#include <cassert>
#include <cstdio>

extern void (*unit_test_left_motor_hook)(int);
extern void (*unit_test_right_motor_hook)(int);

int main() {
    static int left = -1, right = -1;
    unit_test_left_motor_hook = [](int value) { left = value; };
    unit_test_right_motor_hook = [](int value) { right = value; };
    Motordriver driver;
    MotorController motors(driver, 130, 225, 255);
    // Isolate the proportional term so each sample is easy to check.
    PID pid(0.1f, 0.f, 0.f, 4000.f);
    struct Sample { int position, expectedLeft, expectedRight; };
    const Sample samples[] = {{4000,130,130}, {4200,150,110},
                              {3800,110,150}, {8000,255,-95}};
    for (const auto& s : samples) {
        int turn = lroundf(pid.compute(s.position, 0.01f));
        motors.drive(turn);
        std::printf("%d -> %d, %d\n", s.position, left, right);
        assert(left == s.expectedLeft && right == s.expectedRight);
    }
    motors.stop();
    assert(left == 0 && right == 0);
}

#include "aim_lab/pid_test_controller.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>

void require(bool condition, const char* label) {
    if (!condition) throw std::runtime_error(label);
}
bool near(double value, double expected) {
    return std::abs(value - expected) < 1e-9;
}

int main() {
    using aim_lab::PidTestController;
    PidTestController pid(1.0, 0.5, 0.0);
    require(near(pid.step(1.0, 0.0, 0.1), 1.05), "first sample");
    require(near(pid.step(1.0, 0.21, 0.1), 0.8795), "second sample");
    pid.reset();
    require(near(pid.step(1.0, 0.0, 0.1), 1.05), "reset");
    require(near(pid.step(100.0, 0.0, 0.1), 2.0), "positive limit");
    require(near(pid.step(-100.0, 0.0, 0.1), -2.0), "negative limit");
    PidTestController d(0.0, 0.0, 0.2);
    require(near(d.step(1.0, 0.0, 0.1), 0.0), "first derivative");
    require(near(d.step(1.0, 0.5, 0.1), -1.0), "derivative");
    bool rejected = false;
    try { pid.step(1.0, 0.0, 0.0); }
    catch (const std::invalid_argument&) { rejected = true; }
    require(rejected, "zero dt rejected");
    PidTestController loop(1.0, 0.5, 0.0);
    double speed = 0.0;
    for (int i = 0; i < 500; ++i) {
        const double u = loop.step(1.0, speed, 0.1);
        speed += 0.2 * (u - speed);
        require(std::isfinite(speed), "finite simulation");
    }
    require(std::abs(speed - 1.0) < 0.01, "simulated loop settles");
    std::cout << "PASS PID arithmetic, reset, limits, derivative, invalid dt, simulated loop\n";
}

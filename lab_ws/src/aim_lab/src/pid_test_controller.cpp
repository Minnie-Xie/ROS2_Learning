#include "aim_lab/pid_test_controller.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace aim_lab {

PidTestController::PidTestController(double kp, double ki, double kd)
    : kp_(kp), ki_(ki), kd_(kd) {
    if (!std::isfinite(kp) || !std::isfinite(ki) || !std::isfinite(kd))
        throw std::invalid_argument("gains must be finite");
}

double PidTestController::step(double target, double measured, double dt) {
    if (!std::isfinite(target) || !std::isfinite(measured) ||
        !std::isfinite(dt) || dt <= 0.0)
        throw std::invalid_argument("finite input and positive dt required");
    const double error = target - measured;
    integral_ = std::clamp(integral_ + error * dt, -2.0, 2.0);
    const double derivative = have_previous_ ? (error - previous_error_) / dt : 0.0;
    previous_error_ = error;
    have_previous_ = true;
    return std::clamp(kp_ * error + ki_ * integral_ + kd_ * derivative, -2.0, 2.0);
}

void PidTestController::reset() {
    integral_ = 0.0;
    previous_error_ = 0.0;
    have_previous_ = false;
}

}  // namespace aim_lab

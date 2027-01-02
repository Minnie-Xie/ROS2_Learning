#pragma once

namespace aim_lab {

// Teaching-only controller: dimensionless output, fixed integration step.
// No motor interface. Not suitable as a production hardware controller.
class PidTestController {
public:
    PidTestController(double kp, double ki, double kd);
    double step(double target, double measured, double dt);
    void reset();

private:
    double kp_, ki_, kd_;
    double integral_ = 0.0;
    double previous_error_ = 0.0;
    bool have_previous_ = false;
};

}  // namespace aim_lab

#include "aim_lab/pid_test_controller.hpp"
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float64_multi_array.hpp>
#include <chrono>
#include <memory>

class PidTestNode : public rclcpp::Node {
public:
    PidTestNode() : Node("lab_pid_test"), controller_(1.0, 0.5, 0.0) {
        publisher_ = create_publisher<std_msgs::msg::Float64MultiArray>("/lab/pid/sample", 10);
        timer_ = create_wall_timer(std::chrono::milliseconds(100), [this] { tick(); });
        RCLCPP_INFO(get_logger(), "Offline PID test: simulated speed only, no hardware");
    }

private:
    void tick() {
        constexpr double target = 1.0;
        constexpr double dt = 0.1;
        const double measured = speed_;
        const double output = controller_.step(target, measured, dt);
        // Simple first-order toy plant. All quantities are in teaching units.
        speed_ += 0.2 * (output - speed_);
        std_msgs::msg::Float64MultiArray sample;
        sample.data = {target, measured, output, speed_};
        publisher_->publish(sample);
        if (ticks_++ % 10 == 0)
            RCLCPP_INFO(get_logger(), "target=%.3f measured=%.3f output=%.3f next=%.3f",
                        target, measured, output, speed_);
    }

    aim_lab::PidTestController controller_;
    double speed_ = 0.0;
    unsigned ticks_ = 0;
    rclcpp::Publisher<std_msgs::msg::Float64MultiArray>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<PidTestNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}

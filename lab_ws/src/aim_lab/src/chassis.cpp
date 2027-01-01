#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <std_msgs/msg/float64_multi_array.hpp>
#include <chrono>
#include <cmath>
#include <algorithm>
using namespace std::chrono_literals;
using RC = std_msgs::msg::Float64MultiArray;
using Cmd = geometry_msgs::msg::Twist;
using Clock = std::chrono::steady_clock;

class Chassis : public rclcpp::Node {
    Clock::time_point last_{};
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<Cmd>::SharedPtr pub_;
    rclcpp::Subscription<Cmd>::SharedPtr sub_;
    Cmd latest_{};
public:
    Chassis() : Node("lab_chassis") {
        pub_ = create_publisher<Cmd>("/lab/preview", 1);
        sub_ = create_subscription<Cmd>("/lab/cmd", 1,
            [this](const Cmd &m){
                latest_ = m;
                last_ = Clock::now();
            });
        timer_ = create_wall_timer(50ms, [this]{
            Cmd out{};
            if (Clock::now()-last_ < 300ms) out = latest_;
            // 练习扩展点：仅发布预览，无电机接口
            pub_->publish(out);
        });
    }
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<Chassis>();
    rclcpp::spin(node);
    rclcpp::shutdown();
}

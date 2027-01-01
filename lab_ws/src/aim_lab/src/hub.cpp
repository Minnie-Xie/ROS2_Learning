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

class Hub : public rclcpp::Node {
    Clock::time_point last_{};
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<Cmd>::SharedPtr pub_;
    rclcpp::Subscription<RC>::SharedPtr sub_;
    Cmd goal_{};
    static double axis(double v) {
        return std::abs(v) < 0.05 ? 0.0 : v;
    }
    void receive(const RC &msg) {
        goal_ = Cmd{};  // 每帧从零开始，坏帧不能沿用旧指令
        const auto &d = msg.data;
        if (d.size() != 8 || d[5] != 1 || d[6] != 0 || d[7] != 0) return;
        for (int i=0; i<5; ++i)
            if (!std::isfinite(d[i]) || std::abs(d[i]) > 1) return;
        if (d[4] == 0) {
            goal_.linear.x = axis(d[0]);
            goal_.linear.y = axis(d[1]);
            goal_.angular.z = std::clamp(axis(d[2])+axis(d[3]), -1.0, 1.0);
        } else if (d[4] == 1) {
            goal_.angular.z = get_parameter("spin_rate").as_double();
        } else return;
        last_ = Clock::now();
    }
public:
    Hub() : Node("lab_hub") {
        declare_parameter<double>("spin_rate", 1.0);
        pub_ = create_publisher<Cmd>("/lab/cmd", 1);
        sub_ = create_subscription<RC>("/lab/rc", 1,
            [this](const RC &m){ receive(m); });
        timer_ = create_wall_timer(50ms, [this]{
            pub_->publish(Clock::now()-last_ < 300ms ? goal_ : Cmd{});
        });
    }
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<Hub>();
    rclcpp::spin(node);
    rclcpp::shutdown();
}

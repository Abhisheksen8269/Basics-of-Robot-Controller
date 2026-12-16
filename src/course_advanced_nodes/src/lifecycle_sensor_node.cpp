#include <chrono>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;
using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

class LifecycleSensorNode : public rclcpp_lifecycle::LifecycleNode {
public:
  LifecycleSensorNode() : LifecycleNode("lifecycle_sensor"), count_(0) {
    RCLCPP_INFO(this->get_logger(), "State: Unconfigured (node created, doing nothing yet)");
  }

  // Step 1: Configure (load settings, allocate resources, do NOT start publishing yet)
  CallbackReturn on_configure(const rclcpp_lifecycle::State &) override {
    RCLCPP_INFO(this->get_logger(), "on_configure() -> Creating publisher & timer...");
    pub_ = this->create_publisher<std_msgs::msg::String>("lifecycle_chatter", 10);
    timer_ = this->create_wall_timer(1s, [this]() { this->publish_if_active(); });
    return CallbackReturn::SUCCESS;
  }

  // Step 2: Activate (turn the engine on — start publishing!)
  CallbackReturn on_activate(const rclcpp_lifecycle::State & state) override {
    LifecycleNode::on_activate(state);
    RCLCPP_INFO(this->get_logger(), "on_activate() -> Sensor is now ACTIVE and publishing!");
    return CallbackReturn::SUCCESS;
  }

  // Step 3: Deactivate (pause publishing without destroying resources)
  CallbackReturn on_deactivate(const rclcpp_lifecycle::State & state) override {
    LifecycleNode::on_deactivate(state);
    RCLCPP_INFO(this->get_logger(), "on_deactivate() -> Sensor PAUSED.");
    return CallbackReturn::SUCCESS;
  }

  // Step 4: Cleanup (release resources back to Unconfigured)
  CallbackReturn on_cleanup(const rclcpp_lifecycle::State &) override {
    timer_.reset();
    pub_.reset();
    RCLCPP_INFO(this->get_logger(), "on_cleanup() -> Resources released.");
    return CallbackReturn::SUCCESS;
  }

  // Step 5: Shutdown
  CallbackReturn on_shutdown(const rclcpp_lifecycle::State &) override {
    timer_.reset();
    pub_.reset();
    RCLCPP_INFO(this->get_logger(), "on_shutdown() -> Exiting cleanly.");
    return CallbackReturn::SUCCESS;
  }

private:
  void publish_if_active() {
    if (!pub_ || !pub_->is_activated()) {
      return;  // Silently skips publishing while Inactive!
    }
    std_msgs::msg::String msg;
    msg.data = "Active sensor tick #" + std::to_string(++count_);
    RCLCPP_INFO(this->get_logger(), "Publishing: %s", msg.data.c_str());
    pub_->publish(msg);
  }

  rclcpp_lifecycle::LifecyclePublisher<std_msgs::msg::String>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
  int count_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<LifecycleSensorNode>();
  rclcpp::spin(node->get_node_base_interface());
  rclcpp::shutdown();
  return 0;
}


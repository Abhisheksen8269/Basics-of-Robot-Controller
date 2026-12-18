// ==============================================================
// File: 04_service_server.cpp
// Concept: Service Server (Request -> Response)
// ==============================================================
//
// PHYSICAL ANALOGY:
//   Ordering at a fast-food counter:
//   - Customer (Client) asks: "Set speed to 2.5 m/s!" (Request)
//   - Cashier  (Server) checks safety & replies: "OK!" or "Too fast!" (Response)
//
// CONNECTS TO WHAT YOU ALREADY KNOW (cpp_basics_to_oop):
//   - File 03 (if/else): Safety check on `target_speed`.
//   - File 05 (Functions) & File 10 (Encapsulation safety clamp):
//     `handleRequest(request, response)` validates input and fills output!
//
// NEW C++ EXTRAS USED HERE (and WHY):
//   1. `using SetSpeed = course_interfaces::srv::SetSpeed;`
//      Just a nickname! Saves us from typing the super long name every time.
//   2. `SetSpeed::Request` and `SetSpeed::Response` (From `SetSpeed.srv`):
//      Two structs auto-generated from the top & bottom halves of `SetSpeed.srv`!
// ==============================================================

#include "course_interfaces/srv/set_speed.hpp"
#include "rclcpp/rclcpp.hpp"



// Nickname so we can write `SetSpeed` instead of `course_interfaces::srv::SetSpeed`
using SetSpeed = course_interfaces::srv::SetSpeed;

class SpeedServiceServer : public rclcpp::Node {
private:
    rclcpp::Service<SetSpeed>::SharedPtr service_;

    // Runs whenever a Client calls `/set_speed`
    void handleRequest(
        const std::shared_ptr<SetSpeed::Request> request,
        std::shared_ptr<SetSpeed::Response> response)
    {
        // Safety check (just like File 03 if/else and File 10 motor clamp!)
        if (request->target_speed < 0.0 || request->target_speed > 5.0) {
            response->success = false;
            response->message = "Rejected: speed must be between 0.0 and 5.0 m/s";
            RCLCPP_WARN(this->get_logger(), "%s", response->message.c_str());
        } else {
            response->success = true;
            response->message = "Speed accepted: " + std::to_string(request->target_speed) + " m/s";
            RCLCPP_INFO(this->get_logger(), "%s", response->message.c_str());
        }
    }

public:
    SpeedServiceServer() : Node("speed_service_server") {
        service_ = this->create_service<SetSpeed>(
            "set_speed",
            [this](const std::shared_ptr<SetSpeed::Request> req,
                   std::shared_ptr<SetSpeed::Response> res) {
                this->handleRequest(req, res);
            }
        );

        RCLCPP_INFO(this->get_logger(), "Service '/set_speed' is ready for requests!");
    }
};


int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<SpeedServiceServer> node = std::make_shared<SpeedServiceServer>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}

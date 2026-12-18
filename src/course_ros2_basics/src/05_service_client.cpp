// ==============================================================
// File: 05_service_client.cpp
// Concept: Service Client (Calling Another Node's Function)
// ==============================================================
//
// CONNECTS TO WHAT YOU ALREADY KNOW (cpp_basics_to_oop):
//   - File 04 (`while` loop): Wait in a loop until the server wakes up.
//   - File 08 (`struct` + `->`): Fill `request->target_speed = speed;`
//
// NEW C++ EXTRAS USED HERE (and WHY):
//   1. `argc` and `argv` in `main(int argc, char** argv)`:
//      Lets us pass a number from the terminal, e.g. `... 05_service_client 3.2`.
//      `std::atof(argv[1])` (from `<cstdlib>`) converts text "3.2" into `double` 3.2.
//   2. `auto future = client_->async_send_request(request);`:
//      - `auto`: Lets C++ fill in the messy return type automatically.
//      - `future`: Like a restaurant order receipt! You don't have the burger yet,
//        you hold the receipt until `spin_until_future_complete(...)` says it's ready.
// ==============================================================



#include <chrono>
#include <cstdlib>  // For std::atof (string -> double)
#include "rclcpp/rclcpp.hpp"
#include "course_interfaces/srv/set_speed.hpp"

using namespace std::chrono_literals;
using SetSpeed = course_interfaces::srv::SetSpeed;

class SpeedServiceClient : public rclcpp::Node {
private:
    rclcpp::Client<SetSpeed>::SharedPtr client_;

public:
    SpeedServiceClient() : Node("speed_service_client") {
        client_ = this->create_client<SetSpeed>("set_speed");
    }

    void sendSpeedRequest(double speed) {
        // 1. Wait in a while loop until the server node is running
        while (!client_->wait_for_service(1s)) {
            if (!rclcpp::ok()) {
                return;  // User pressed Ctrl+C
            }
            RCLCPP_INFO(this->get_logger(), "Waiting for '/set_speed' server...");
        }

        // 2. Pack the Request struct
        std::shared_ptr<SetSpeed::Request> request = std::make_shared<SetSpeed::Request>();
        request->target_speed = speed;

        // 3. Send request and get a "receipt" (future)
        auto future = client_->async_send_request(request);

        // 4. Wait until the reply arrives
        if (rclcpp::spin_until_future_complete(this->get_node_base_interface(), future) ==
            rclcpp::FutureReturnCode::SUCCESS) {
            std::shared_ptr<SetSpeed::Response> res = future.get();
            RCLCPP_INFO(this->get_logger(), "Server replied -> success=%s, message='%s'",
                        res->success ? "true" : "false",
                        res->message.c_str());
        } else {
            RCLCPP_ERROR(this->get_logger(), "Failed to reach '/set_speed' service.");
        }
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);


    // If user typed a speed (e.g. 3.2), use it; otherwise default to 2.5
    double speed = 2.5;
    
    if (argc > 1) {
        speed = std::atof(argv[1]);
    }

    std::shared_ptr<SpeedServiceClient> node = std::make_shared<SpeedServiceClient>();
    node->sendSpeedRequest(speed);

    rclcpp::shutdown();
    return 0;
}

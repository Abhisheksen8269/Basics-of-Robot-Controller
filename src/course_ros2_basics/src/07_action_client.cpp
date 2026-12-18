// ==============================================================
// File: 07_action_client.cpp
// Concept: Action Client (Send Goal & Watch Live Feedback)
// ==============================================================
//
// CONNECTS TO WHAT YOU ALREADY KNOW (cpp_basics_to_oop):
//   - File 08 (`struct`): `MoveDistance::Goal` and `SendGoalOptions` are structs
//     whose fields we fill with `.` (dot operator)!
//   - File 05 (Functions): `onFeedback` and `onResult` are separate functions
//     triggered at different stages of the mission.
//
// NEW C++ EXTRAS USED HERE (and WHY):
//   1. `rclcpp_action::Client<MoveDistance>` (From `rclcpp_action`):
//      Action client helper that manages goal, feedback, and result callbacks.
//   2. `rclcpp::shutdown()` inside `onResult`:
//      Once our goal finishes and we get the final Result, we tell `spin()`
//      to stop so the client program exits cleanly.
// ==============================================================

#include <chrono>
#include <cstdlib>
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "course_interfaces/action/move_distance.hpp"

using namespace std::chrono_literals;
using MoveDistance = course_interfaces::action::MoveDistance;
using GoalHandleMove = rclcpp_action::ClientGoalHandle<MoveDistance>;

class MoveActionClient : public rclcpp::Node {
private:
    rclcpp_action::Client<MoveDistance>::SharedPtr client_;

    void onFeedback(const std::shared_ptr<const MoveDistance::Feedback> feedback) {
        RCLCPP_INFO(this->get_logger(), "Live progress: %.2f m", feedback->current_distance);
    }

    void onResult(const GoalHandleMove::WrappedResult& wrapped) {
        RCLCPP_INFO(this->get_logger(), "Mission finished! success=%s, final=%.2f m",
                    wrapped.result->success ? "true" : "false",
                    wrapped.result->final_distance);
        rclcpp::shutdown();  // Done! Exit the spin() loop.
    }

public:
    MoveActionClient() : Node("move_action_client") {
        client_ = rclcpp_action::create_client<MoveDistance>(this, "move_distance");
    }

    void sendGoal(double distance) {
        if (!client_->wait_for_action_server(5s)) {
            RCLCPP_ERROR(this->get_logger(), "Action server '/move_distance' not found!");
            rclcpp::shutdown();
            return;
        }

        // Fill Goal struct (File 08)
        MoveDistance::Goal goal;
        goal.target_distance = distance;

        // Fill Options struct with our 2 callback mini-functions
        rclcpp_action::Client<MoveDistance>::SendGoalOptions options;
        options.feedback_callback =
            [this](GoalHandleMove::SharedPtr,
                   const std::shared_ptr<const MoveDistance::Feedback> feedback) {
                this->onFeedback(feedback);
            };
        options.result_callback =
            [this](const GoalHandleMove::WrappedResult& wrapped) {
                this->onResult(wrapped);
            };

        RCLCPP_INFO(this->get_logger(), "Sending goal: move %.2f m", distance);
        client_->async_send_goal(goal, options);
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);

    double distance = 3.0;
    if (argc > 1) {
        distance = std::atof(argv[1]);
    }

    std::shared_ptr<MoveActionClient> node = std::make_shared<MoveActionClient>();
    node->sendGoal(distance);

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}


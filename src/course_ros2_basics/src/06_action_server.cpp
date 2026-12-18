// ==============================================================
// File: 06_action_server.cpp
// Concept: Action Server (Goal -> Feedback -> Result)
// ==============================================================
//
// PHYSICAL ANALOGY:
//   Ordering pizza delivery (or telling a robot "Drive 3 meters"):
//   1. Goal     = "Drive 3.0 meters"
//   2. Feedback = "Moved 0.5m... 1.0m... 1.5m..." (live progress)
//   3. Result   = "Arrived at 3.0m! success = true"
//   Plus: The client can CANCEL the order halfway!
//
// CONNECTS TO WHAT YOU ALREADY KNOW (cpp_basics_to_oop):
//   - File 04 (`while` loop): Loop step-by-step until `traveled >= target`.
//   - File 03 (`if`): Reject negative distances or stop if canceled.
//
// NEW C++ EXTRAS USED HERE (and WHY):
//   1. `#include "rclcpp_action/rclcpp_action.hpp"` (From `rclcpp_action` package):
//      Adds Action server/client support to ROS 2.
//   2. `std::thread(...).detach()` (From `<thread>`):
//      Driving 3 meters takes several seconds! If we ran the `while` loop
//      directly inside ROS 2's main callback, the node would freeze and ignore
//      cancel buttons. A `thread` runs the driving loop in the background!
//   3. `std::this_thread::sleep_for(500ms)` (From `<thread>`):
//      Pauses our background driving thread for 0.5s per step.
// ==============================================================

#include <algorithm>  // For std::min
#include <chrono>
#include <thread>     // For running long task in background
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "course_interfaces/action/move_distance.hpp"

using namespace std::chrono_literals;
using MoveDistance = course_interfaces::action::MoveDistance;
using GoalHandleMove = rclcpp_action::ServerGoalHandle<MoveDistance>;

class MoveActionServer : public rclcpp::Node {
private:
    rclcpp_action::Server<MoveDistance>::SharedPtr action_server_;

    
    // Background driving loop (runs in its own thread)
    void executeMove(const std::shared_ptr<GoalHandleMove> goal_handle) {
        const std::shared_ptr<const MoveDistance::Goal> goal = goal_handle->get_goal();
        std::shared_ptr<MoveDistance::Feedback> feedback = std::make_shared<MoveDistance::Feedback>();
        std::shared_ptr<MoveDistance::Result> result = std::make_shared<MoveDistance::Result>();

        double traveled = 0.0;
        double step = 0.5;

        while (traveled < goal->target_distance && rclcpp::ok()) {
            // Check if client pressed Cancel!
            if (goal_handle->is_canceling()) {
                result->final_distance = traveled;
                result->success = false;
                goal_handle->canceled(result);
                RCLCPP_WARN(this->get_logger(), "Goal canceled at %.2f m", traveled);
                return;
            }

            // Move one step forward and send Feedback
            traveled = std::min(traveled + step, goal->target_distance);
            feedback->current_distance = traveled;
            goal_handle->publish_feedback(feedback);

            RCLCPP_INFO(this->get_logger(), "Feedback: %.2f / %.2f m",
                        traveled, goal->target_distance);

            std::this_thread::sleep_for(500ms);
        }

        // Finished! Send final Result
        result->final_distance = traveled;
        result->success = true;
        goal_handle->succeed(result);
        RCLCPP_INFO(this->get_logger(), "Goal succeeded! Final distance = %.2f m", traveled);
    }

public:
    MoveActionServer() : Node("move_action_server") {
        action_server_ = rclcpp_action::create_server<MoveDistance>(
            this,
            "move_distance",
            // Callback 1: Should we accept this goal?
            [this](const rclcpp_action::GoalUUID&,
                   std::shared_ptr<const MoveDistance::Goal> goal) {
                if (goal->target_distance <= 0.0) {
                    RCLCPP_WARN(this->get_logger(), "Goal rejected: distance must be > 0");
                    return rclcpp_action::GoalResponse::REJECT;
                }
                RCLCPP_INFO(this->get_logger(), "Goal accepted: move %.2f m", goal->target_distance);
                return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
            },
            // Callback 2: Should we allow canceling?
            [this](const std::shared_ptr<GoalHandleMove>) {
                RCLCPP_INFO(this->get_logger(), "Cancel request accepted.");
                return rclcpp_action::CancelResponse::ACCEPT;
            },
            // Callback 3: Start moving in a background thread
            [this](const std::shared_ptr<GoalHandleMove> goal_handle) {
                std::thread([this, goal_handle]() {
                    this->executeMove(goal_handle);
                }).detach();
            }
        );
        //std::thread(&MoveActionServer::executeMove, this, goal_handle);

        RCLCPP_INFO(this->get_logger(), "Action '/move_distance' is ready!");
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<MoveActionServer> node = std::make_shared<MoveActionServer>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}

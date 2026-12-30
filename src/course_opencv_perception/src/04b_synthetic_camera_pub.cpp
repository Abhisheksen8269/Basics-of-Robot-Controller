// ==============================================================
// File: 04b_synthetic_camera_pub.cpp
// Helper: Publishes `cyber_eye.jpg` as a live ROS 2 camera topic!
// ==============================================================

#include <chrono>
#include <cmath>
#include <memory>
#include "cv_bridge/cv_bridge.h"
#include "opencv2/opencv.hpp"
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"

using namespace std::chrono_literals;

class SyntheticCameraPub : public rclcpp::Node {
private:
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    cv::Mat base_image_;
    double angle_;

    void publishNextFrame() {
        angle_ = angle_ + 0.1;
        cv::Mat frame = base_image_.clone();

        // Draw a moving red dot so you can see live motion in rqt_image_view / RViz!
        int x = (frame.cols / 2) + (int)(100.0 * std::cos(angle_));
        int y = (frame.rows / 2) + (int)(60.0 * std::sin(angle_));
        cv::circle(frame, cv::Point(x, y), 14, cv::Scalar(0, 0, 255), -1);

        std_msgs::msg::Header header;
        header.stamp = this->get_clock()->now();
        header.frame_id = "camera_link";

        
        cv_bridge::CvImage cv_img(header, "bgr8", frame);
        pub_->publish(*cv_img.toImageMsg());
    }

public:
    SyntheticCameraPub() : Node("synthetic_camera_pub") {
        angle_ = 0.0;
        base_image_ = cv::imread(DEFAULT_IMAGE_PATH);
        if (base_image_.empty()) {
            base_image_ = cv::Mat(360, 640, CV_8UC3, cv::Scalar(40, 40, 40));
        }

        pub_ = this->create_publisher<sensor_msgs::msg::Image>("/camera/image_raw", 10);
        timer_ = this->create_wall_timer(100ms, [this]() { this->publishNextFrame(); });

        RCLCPP_INFO(this->get_logger(), "Publishing cyber_eye stream on /camera/image_raw");
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<SyntheticCameraPub> node = std::make_shared<SyntheticCameraPub>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}

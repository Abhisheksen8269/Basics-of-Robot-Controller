// ==============================================================
// File: 04_cv_bridge_node.cpp
// Topic: cv_bridge Conversions (ROS 2 <-> OpenCV)
// ==============================================================
//
// WHY DO WE NEED cv_bridge?
//   - ROS 2 sends images as `sensor_msgs::msg::Image`.
//   - OpenCV uses `cv::Mat`.
//   - `cv_bridge` converts between the two!
//
// HOW TO RUN:
//   Terminal 1: ros2 run course_opencv_perception 04b_synthetic_camera_pub
//   Terminal 2: ros2 run course_opencv_perception 04_cv_bridge_node
//   Terminal 3: ros2 run rqt_image_view rqt_image_view
// ==============================================================

#include <memory>
#include <string>
#include "cv_bridge/cv_bridge.h"
#include "opencv2/opencv.hpp"
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"

class CvBridgeNode : public rclcpp::Node {
private:
    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr sub_;
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr pub_;
    int frame_count_;

    void onImageReceived(const sensor_msgs::msg::Image::ConstSharedPtr msg) {
        // 1. Convert ROS Image -> OpenCV cv::Mat (BGR color)
        cv_bridge::CvImagePtr cv_ptr;
        try {
            cv_ptr = cv_bridge::toCvCopy(msg, "bgr8");
        } catch (const cv_bridge::Exception& err) {
            RCLCPP_ERROR(this->get_logger(), "cv_bridge failed: %s", err.what());
            return;
        }

        cv::Mat frame = cv_ptr->image;
        frame_count_ = frame_count_ + 1;

        // 2. Draw a yellow crosshair at the center of the image
        int cx = frame.cols / 2;
        int cy = frame.rows / 2;
        cv::line(frame, cv::Point(cx - 25, cy), cv::Point(cx + 25, cy), cv::Scalar(0, 255, 255), 2);
        cv::line(frame, cv::Point(cx, cy - 25), cv::Point(cx, cy + 25), cv::Scalar(0, 255, 255), 2);

        std::string text = "Frame #" + std::to_string(frame_count_);
        cv::putText(frame, text, cv::Point(15, 30),
                    cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0, 255, 0), 2);

        // 3. Convert OpenCV cv::Mat -> ROS Image and publish!
        cv_bridge::CvImage out_cv_img(msg->header, "bgr8", frame);
        pub_->publish(*out_cv_img.toImageMsg());
    }

public:
    CvBridgeNode() : Node("cv_bridge_processor_node") {
        frame_count_ = 0;

        sub_ = this->create_subscription<sensor_msgs::msg::Image>(
            "/camera/image_raw", 10,
            [this](const sensor_msgs::msg::Image::ConstSharedPtr msg) {
                this->onImageReceived(msg);
            });

        pub_ = this->create_publisher<sensor_msgs::msg::Image>("/camera/image_processed", 10);

        RCLCPP_INFO(this->get_logger(),
                    "Listening on /camera/image_raw -> publishing /camera/image_processed");
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<CvBridgeNode> node = std::make_shared<CvBridgeNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}

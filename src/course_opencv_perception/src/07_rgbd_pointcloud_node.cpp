// ==============================================================
// File: 07_rgbd_pointcloud_node.cpp
// Topic: RGB-D Point Clouds in ROS 2 & RViz2 (Simple Version)
// ==============================================================
//
// HOW 2D PIXEL (u, v) + DEPTH (Z) BECOMES A 3D POINT (X, Y, Z):
//   X = (u - cx) * Z / fx
//   Y = (v - cy) * Z / fy
//   Z = depth at pixel (v, u)
//
// WHAT THIS NODE DOES:
//   Uses `cyber_eye.jpg` as Color, gives the glowing center eye a closer
//   depth (1.2 m) and the background circuits 2.5 m, then publishes a
//   real colored 3D PointCloud2 (`/rgbd/points`) for RViz2!
// ==============================================================

#include <chrono>
#include <cmath>
#include <memory>
#include "cv_bridge/cv_bridge.h"
#include "opencv2/opencv.hpp"
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "sensor_msgs/msg/point_cloud2.hpp"
#include "sensor_msgs/point_cloud2_iterator.hpp"

using namespace std::chrono_literals;

class RgbdPointCloudNode : public rclcpp::Node {
private:
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr color_pub_;
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr depth_pub_;
    rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr cloud_pub_;
    rclcpp::TimerBase::SharedPtr timer_;

    cv::Mat color_img_;
    cv::Mat depth_img_;

    // Simple pinhole camera intrinsics
    double fx_ = 160.0;
    double fy_ = 160.0;
    double cx_ = 80.0;
    double cy_ = 60.0;

    void prepareImages() {
        cv::Mat raw = cv::imread(DEFAULT_IMAGE_PATH);
        if (raw.empty()) {
            raw = cv::Mat(120, 160, CV_8UC3, cv::Scalar(100, 140, 180));
        }

        // Resize to 160x120 so RViz renders smoothly
        cv::resize(raw, color_img_, cv::Size(160, 120));
        cx_ = color_img_.cols / 2.0;
        cy_ = color_img_.rows / 2.0;

        // Create matching depth map (2.5m background, 1.2m center eye circle)
        depth_img_ = cv::Mat(color_img_.rows, color_img_.cols, CV_32FC1, cv::Scalar(2.5f));
        cv::circle(depth_img_, cv::Point((int)cx_, (int)cy_), 35, cv::Scalar(1.2f), -1);
    }

    void publishAll() {
        std_msgs::msg::Header header;
        header.stamp = this->get_clock()->now();
        header.frame_id = "camera_link";

        // 1. Publish Color & Depth images
        color_pub_->publish(*cv_bridge::CvImage(header, "bgr8", color_img_).toImageMsg());
        depth_pub_->publish(*cv_bridge::CvImage(header, "32FC1", depth_img_).toImageMsg());

        // 2. Build PointCloud2 (XYZRGB) from every pixel
        sensor_msgs::msg::PointCloud2 cloud;
        cloud.header = header;
        cloud.height = color_img_.rows;
        cloud.width = color_img_.cols;
        cloud.is_dense = true;
        cloud.is_bigendian = false;

        sensor_msgs::PointCloud2Modifier modifier(cloud);
        modifier.setPointCloud2FieldsByString(2, "xyz", "rgb");
        modifier.resize(color_img_.rows * color_img_.cols);

        sensor_msgs::PointCloud2Iterator<float> out_x(cloud, "x");
        sensor_msgs::PointCloud2Iterator<float> out_y(cloud, "y");
        sensor_msgs::PointCloud2Iterator<float> out_z(cloud, "z");
        sensor_msgs::PointCloud2Iterator<uint8_t> out_r(cloud, "r");
        sensor_msgs::PointCloud2Iterator<uint8_t> out_g(cloud, "g");
        sensor_msgs::PointCloud2Iterator<uint8_t> out_b(cloud, "b");

        for (int v = 0; v < color_img_.rows; v++) {
            for (int u = 0; u < color_img_.cols; u++) {
                float z = depth_img_.at<float>(v, u);
                float x = (float)((u - cx_) * z / fx_);
                float y = (float)((v - cy_) * z / fy_);

                // Forward = +X, Left = +Y, Up = +Z in RViz
                *out_x = z;
                *out_y = -x;
                *out_z = -y;

                cv::Vec3b bgr = color_img_.at<cv::Vec3b>(v, u);
                *out_b = bgr[0];
                *out_g = bgr[1];
                *out_r = bgr[2];

                ++out_x; ++out_y; ++out_z;
                ++out_r; ++out_g; ++out_b;
            }
        }

        cloud_pub_->publish(cloud);
    }

public:
    RgbdPointCloudNode() : Node("rgbd_pointcloud_node") {
        prepareImages();

        color_pub_ = this->create_publisher<sensor_msgs::msg::Image>("/rgbd/color", 10);
        depth_pub_ = this->create_publisher<sensor_msgs::msg::Image>("/rgbd/depth", 10);
        cloud_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>("/rgbd/points", 10);

        timer_ = this->create_wall_timer(200ms, [this]() { this->publishAll(); });
        RCLCPP_INFO(this->get_logger(),
                    "Publishing cyber_eye PointCloud2 on /rgbd/points (Fixed Frame: camera_link)");
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<RgbdPointCloudNode> node = std::make_shared<RgbdPointCloudNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}

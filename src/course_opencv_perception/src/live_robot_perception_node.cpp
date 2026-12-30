// ==============================================================
// File: live_robot_perception_node.cpp
// Topic: Live OpenCV Perception on Gazebo Robot Front Camera
// ==============================================================
//
// HOW TO DEMO LIVE IN CLASS:
//   Terminal 1: ros2 launch course_tf2_and_urdf sim_robot.launch.py
//   Terminal 2: ros2 run course_opencv_perception live_robot_perception_node
//   Terminal 3 (optional):
//     ros2 run course_tf2_and_urdf obstacle_avoid_nav_node --ros-args -p use_sim_time:=true
//
// SWITCH USE CASES LIVE (press keys 1-7 in OpenCV window OR use ros2 param set):
//   1 = colorspaces (BGR | Gray | HSV)
//   2 = edges       (GaussianBlur + Canny Edges)
//   3 = contours    (Threshold + Contours + Blobs)
//   4 = hsv         (Red / Blue / Green Obstacle Color & Shape Detection)
//   5 = orb         (Live ORB Feature Matching across frames)
//   6 = flow        (Live Lucas-Kanade Optical Flow motion arrows)
//   7 = depth       (Live Depth Distance in meters to Center & Green/Red targets)
// ==============================================================

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

#include "cv_bridge/cv_bridge.h"
#include "opencv2/opencv.hpp"
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"

bool hasScreen() {
    const char* display = std::getenv("DISPLAY");
    return (display != nullptr && display[0] != '\0');
}

bool isBetterMatch(const cv::DMatch& a, const cv::DMatch& b) {
    return a.distance < b.distance;
}

class LiveRobotPerceptionNode : public rclcpp::Node {
private:
    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr rgb_sub_;
    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr depth_sub_;
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr out_pub_;

    // Memory for frame-to-frame modes (ORB matching & Optical Flow)
    cv::Mat prev_gray_;
    cv::Mat prev_bgr_;
    std::vector<cv::Point2f> flow_pts_;
    cv::Mat latest_depth_;
    bool has_depth_ = false;
    bool show_window_ = true;

    // Mode 1: BGR | Grayscale | HSV side-by-side
    cv::Mat runColorSpaces(const cv::Mat& bgr) {
        cv::Mat gray, gray_bgr, hsv, combined;
        cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);
        cv::cvtColor(gray, gray_bgr, cv::COLOR_GRAY2BGR);
        cv::cvtColor(bgr, hsv, cv::COLOR_BGR2HSV);

        std::vector<cv::Mat> panels = {bgr, gray_bgr, hsv};
        cv::hconcat(panels, combined);
        cv::resize(combined, combined, cv::Size(bgr.cols * 2, bgr.rows));
        cv::putText(combined, "BGR | GRAY | HSV", cv::Point(10, 22),
                    cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);
        return combined;
    }

    // Mode 2: Gaussian Blur + Canny Edge Detection
    cv::Mat runEdges(const cv::Mat& bgr) {
        cv::Mat gray, blur, edges, out;
        cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);
        cv::GaussianBlur(gray, blur, cv::Size(5, 5), 1.5);
        cv::Canny(blur, edges, 50, 150);
        cv::cvtColor(edges, out, cv::COLOR_GRAY2BGR);
        cv::putText(out, "Mode 2: Canny Edges", cv::Point(10, 22),
                    cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 0), 2);
        return out;
    }

    // Mode 3: Threshold + Contours + Blob Detection
    cv::Mat runContoursAndBlobs(const cv::Mat& bgr) {
        cv::Mat gray, edges, out = bgr.clone();
        cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);
        cv::Canny(gray, edges, 60, 160);

        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(edges, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
        int count = 0;
        for (int i = 0; i < (int)contours.size(); i++) {
            if (cv::contourArea(contours[i]) < 200.0) {
                continue;
            }
            count = count + 1;
            cv::Rect box = cv::boundingRect(contours[i]);
            cv::drawContours(out, contours, i, cv::Scalar(0, 255, 0), 2);
            cv::rectangle(out, box, cv::Scalar(255, 255, 0), 1);
        }

        cv::putText(out, "Mode 3: Contours=" + std::to_string(count), cv::Point(10, 22),
                    cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);
        return out;
    }

    // Helper for Mode 4: detect one HSV color range and label shapes
    void detectColorLabel(const cv::Mat& hsv, cv::Mat& out,
                          const cv::Scalar& low, const cv::Scalar& high,
                          const std::string& label, const cv::Scalar& box_color) {
        cv::Mat mask;
        cv::inRange(hsv, low, high, mask);
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        for (int i = 0; i < (int)contours.size(); i++) {
            if (cv::contourArea(contours[i]) < 250.0) {
                continue;
            }
            cv::Rect box = cv::boundingRect(contours[i]);
            cv::rectangle(out, box, box_color, 2);
            cv::putText(out, label, cv::Point(box.x, std::max(15, box.y - 5)),
                        cv::FONT_HERSHEY_SIMPLEX, 0.5, box_color, 2);
        }
    }

    // Mode 4: HSV Color & Shape Detection (Red, Blue, Green obstacles in Gazebo!)
    cv::Mat runHsvDetection(const cv::Mat& bgr) {
        cv::Mat hsv, out = bgr.clone();
        cv::cvtColor(bgr, hsv, cv::COLOR_BGR2HSV);

        detectColorLabel(hsv, out, cv::Scalar(0, 80, 50), cv::Scalar(18, 255, 255),
                         "RED BOX", cv::Scalar(0, 80, 255));
        detectColorLabel(hsv, out, cv::Scalar(95, 80, 50), cv::Scalar(130, 255, 255),
                         "BLUE BOX", cv::Scalar(255, 160, 0));
        detectColorLabel(hsv, out, cv::Scalar(35, 80, 50), cv::Scalar(85, 255, 255),
                         "GREEN CYL", cv::Scalar(0, 255, 0));

        cv::putText(out, "Mode 4: HSV Color Detection", cv::Point(10, 22),
                    cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(255, 255, 255), 2);
        return out;
    }

    // Mode 5: Live ORB Feature Matching between previous & current camera frames
    cv::Mat runOrbFeatures(const cv::Mat& bgr) {
        cv::Mat gray, out;
        cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);

        if (prev_gray_.empty()) {
            prev_gray_ = gray.clone();
            prev_bgr_ = bgr.clone();
            return bgr.clone();
        }

        cv::Ptr<cv::ORB> orb = cv::ORB::create(150);
        std::vector<cv::KeyPoint> kp1, kp2;
        cv::Mat d1, d2;
        orb->detectAndCompute(prev_gray_, cv::noArray(), kp1, d1);
        orb->detectAndCompute(gray, cv::noArray(), kp2, d2);

        if (!d1.empty() && !d2.empty()) {
            cv::BFMatcher matcher(cv::NORM_HAMMING, true);
            std::vector<cv::DMatch> matches;
            matcher.match(d1, d2, matches);
            std::sort(matches.begin(), matches.end(), isBetterMatch);
            if (matches.size() > 25) {
                matches.resize(25);
            }
            cv::drawMatches(prev_bgr_, kp1, bgr, kp2, matches, out);
        } else {
            out = bgr.clone();
        }

        prev_gray_ = gray.clone();
        prev_bgr_ = bgr.clone();
        cv::putText(out, "Mode 5: Live ORB Matches", cv::Point(10, 22),
                    cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);
        return out;
    }

    // Mode 6: Live Lucas-Kanade Optical Flow arrows
    cv::Mat runOpticalFlow(const cv::Mat& bgr) {
        cv::Mat gray, out = bgr.clone();
        cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);

        if (prev_gray_.empty() || flow_pts_.size() < 10) {
            cv::goodFeaturesToTrack(gray, flow_pts_, 40, 0.05, 12);
            prev_gray_ = gray.clone();
            cv::putText(out, "Mode 6: Optical Flow (locking corners...)", cv::Point(10, 22),
                        cv::FONT_HERSHEY_SIMPLEX, 0.55, cv::Scalar(0, 255, 255), 2);
            return out;
        }

        std::vector<cv::Point2f> next_pts;
        std::vector<uchar> status;
        std::vector<float> err;
        cv::calcOpticalFlowPyrLK(prev_gray_, gray, flow_pts_, next_pts, status, err);

        std::vector<cv::Point2f> good;
        for (int i = 0; i < (int)flow_pts_.size(); i++) {
            if (status[i] == 1) {
                cv::arrowedLine(out, flow_pts_[i], next_pts[i], cv::Scalar(0, 255, 0), 2);
                cv::circle(out, next_pts[i], 3, cv::Scalar(0, 255, 255), -1);
                good.push_back(next_pts[i]);
            }
        }

        prev_gray_ = gray.clone();
        flow_pts_ = good;
        cv::putText(out, "Mode 6: Optical Flow (" + std::to_string(good.size()) + " pts)",
                    cv::Point(10, 22), cv::FONT_HERSHEY_SIMPLEX, 0.55, cv::Scalar(0, 255, 0), 2);
        return out;
    }

    // Mode 7: Live Depth Distance estimation using Gazebo /camera/depth_image
    cv::Mat runDepthDistance(const cv::Mat& bgr) {
        cv::Mat out = bgr.clone();
        if (!has_depth_ || latest_depth_.empty()) {
            cv::putText(out, "Mode 7: Waiting for /camera/depth_image...", cv::Point(10, 22),
                        cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 120, 255), 2);
            return out;
        }

        // Measure distance right at image center crosshair
        int cx = latest_depth_.cols / 2;
        int cy = latest_depth_.rows / 2;
        float center_z = latest_depth_.at<float>(cy, cx);

        cv::line(out, cv::Point(cx - 12, cy), cv::Point(cx + 12, cy), cv::Scalar(0, 255, 255), 2);
        cv::line(out, cv::Point(cx, cy - 12), cv::Point(cx, cy + 12), cv::Scalar(0, 255, 255), 2);

        std::string center_txt = std::isfinite(center_z)
            ? ("Center Depth=" + std::to_string(center_z).substr(0, 4) + "m")
            : "Center Depth=inf";
        cv::putText(out, center_txt, cv::Point(10, 22),
                    cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);

        // Also detect Green cylinder & measure its depth!
        cv::Mat hsv, green_mask;
        cv::cvtColor(bgr, hsv, cv::COLOR_BGR2HSV);
        cv::inRange(hsv, cv::Scalar(35, 80, 50), cv::Scalar(85, 255, 255), green_mask);
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(green_mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
        for (int i = 0; i < (int)contours.size(); i++) {
            if (cv::contourArea(contours[i]) < 200.0) {
                continue;
            }
            cv::Rect box = cv::boundingRect(contours[i]);
            int u = box.x + box.width / 2;
            int v = box.y + box.height / 2;
            if (v >= 0 && v < latest_depth_.rows && u >= 0 && u < latest_depth_.cols) {
                float d = latest_depth_.at<float>(v, u);
                std::string label = std::isfinite(d)
                    ? ("Green: " + std::to_string(d).substr(0, 4) + "m")
                    : "Green";
                cv::rectangle(out, box, cv::Scalar(0, 255, 0), 2);
                cv::putText(out, label, cv::Point(box.x, std::max(15, box.y - 5)),
                            cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 255, 0), 2);
            }
        }
        return out;
    }

    void onDepth(const sensor_msgs::msg::Image::ConstSharedPtr msg) {
        try {
            latest_depth_ = cv_bridge::toCvCopy(msg, "32FC1")->image;
            has_depth_ = true;
        } catch (const cv_bridge::Exception&) {
            // Ignore malformed depth frame
        }
    }

    void onRgb(const sensor_msgs::msg::Image::ConstSharedPtr msg) {
        cv::Mat frame;
        try {
            frame = cv_bridge::toCvCopy(msg, "bgr8")->image;
        } catch (const cv_bridge::Exception& e) {
            RCLCPP_ERROR(this->get_logger(), "cv_bridge error: %s", e.what());
            return;
        }

        std::string mode = this->get_parameter("mode").as_string();
        cv::Mat processed;

        if (mode == "colorspaces") {
            processed = runColorSpaces(frame);
        } else if (mode == "edges") {
            processed = runEdges(frame);
        } else if (mode == "contours") {
            processed = runContoursAndBlobs(frame);
        } else if (mode == "hsv") {
            processed = runHsvDetection(frame);
        } else if (mode == "orb") {
            processed = runOrbFeatures(frame);
        } else if (mode == "flow") {
            processed = runOpticalFlow(frame);
        } else if (mode == "depth") {
            processed = runDepthDistance(frame);
        } else {
            processed = frame.clone();
        }

        // Publish processed image so RViz2 "OpenCVProcessed" shows it live!
        cv_bridge::CvImage out_msg(msg->header, "bgr8", processed);
        out_pub_->publish(*out_msg.toImageMsg());

        if (show_window_ && hasScreen()) {
            cv::imshow("Live Robot Perception (Press keys 1-7 to switch mode)", processed);
            int key = cv::waitKey(1);
            if (key == '1') this->set_parameter(rclcpp::Parameter("mode", "colorspaces"));
            if (key == '2') this->set_parameter(rclcpp::Parameter("mode", "edges"));
            if (key == '3') this->set_parameter(rclcpp::Parameter("mode", "contours"));
            if (key == '4') this->set_parameter(rclcpp::Parameter("mode", "hsv"));
            if (key == '5') this->set_parameter(rclcpp::Parameter("mode", "orb"));
            if (key == '6') this->set_parameter(rclcpp::Parameter("mode", "flow"));
            if (key == '7') this->set_parameter(rclcpp::Parameter("mode", "depth"));
            if (key == 'q') rclcpp::shutdown();
        }
    }

public:
    LiveRobotPerceptionNode() : Node("live_robot_perception") {
        this->declare_parameter<std::string>("mode", "hsv");
        this->declare_parameter<bool>("show_window", true);
        show_window_ = this->get_parameter("show_window").as_bool();

        rgb_sub_ = this->create_subscription<sensor_msgs::msg::Image>(
            "/camera/image_raw", rclcpp::SensorDataQoS(),
            [this](const sensor_msgs::msg::Image::ConstSharedPtr msg) {
                this->onRgb(msg);
            });

        depth_sub_ = this->create_subscription<sensor_msgs::msg::Image>(
            "/camera/depth_image", rclcpp::SensorDataQoS(),
            [this](const sensor_msgs::msg::Image::ConstSharedPtr msg) {
                this->onDepth(msg);
            });

        out_pub_ = this->create_publisher<sensor_msgs::msg::Image>("/camera/image_processed", 10);

        RCLCPP_INFO(this->get_logger(),
                    "LiveRobotPerceptionNode ready! Listening on /camera/image_raw & /camera/depth_image");
        RCLCPP_INFO(this->get_logger(),
                    "Switch modes with keys 1-7 or: ros2 param set /live_robot_perception mode <colorspaces|edges|contours|hsv|orb|flow|depth>");
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<LiveRobotPerceptionNode> node = std::make_shared<LiveRobotPerceptionNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}


// ==============================================================
// File: 12_depth_pose_estimation.cpp
// Topic: Depth-Based Pose & Distance Estimation (Simple Version)
// ==============================================================
//
// WHAT THIS PROGRAM DOES:
//   Method A (RGB-D Distance):
//     Finds the green eye ring in `cyber_eye.jpg` using HSV, grabs its center
//     pixel (u, v), reads Depth `Z`, and calculates 3D (X, Y, Z) + Distance!
//   Method B (6-DoF Pose with `solvePnP`):
//     Given 4 corners of a known 20cm x 20cm target, estimates 3D rotation
//     (`rvec`) and position (`tvec`) and draws Red/Green/Blue 3D axes!
// ==============================================================

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <opencv2/opencv.hpp>

bool hasScreen() {
    const char* display = std::getenv("DISPLAY");
    return (display != nullptr && display[0] != '\0');
}

int main() {
    cv::Mat img = cv::imread(DEFAULT_IMAGE_PATH);
    if (img.empty()) {
        std::cout << "Could not open cyber_eye.jpg\n";
        return 1;
    }

    double fx = 450.0, fy = 450.0;
    double cx = img.cols / 2.0;
    double cy = img.rows / 2.0;

    cv::Mat K = (cv::Mat_<double>(3, 3) <<
        fx, 0.0, cx,
        0.0, fy, cy,
        0.0, 0.0, 1.0);
    cv::Mat dist = cv::Mat::zeros(1, 5, CV_64F);

    // --- METHOD A: Find Green Eye Center + Read Depth ---
    // Simulate a depth image: background = 3.0m, center eye region = 1.45m
    cv::Mat depth(img.rows, img.cols, CV_32FC1, cv::Scalar(3.0f));
    cv::circle(depth, cv::Point((int)cx, (int)cy), 80, cv::Scalar(1.45f), -1);

    cv::Mat hsv, green_mask;
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);
    cv::inRange(hsv, cv::Scalar(35, 70, 60), cv::Scalar(85, 255, 255), green_mask);

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(green_mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    // Pick largest green contour
    int best_i = -1;
    double best_area = 0.0;
    for (int i = 0; i < (int)contours.size(); i++) {
        double area = cv::contourArea(contours[i]);
        if (area > best_area) {
            best_area = area;
            best_i = i;
        }
    }

    if (best_i >= 0) {
        cv::Moments m = cv::moments(contours[best_i]);
        int u = (int)(m.m10 / m.m00);
        int v = (int)(m.m01 / m.m00);
        float z = depth.at<float>(v, u);

        double X = (u - cx) * z / fx;
        double Y = (v - cy) * z / fy;
        double distance_m = std::sqrt(X * X + Y * Y + z * z);

        std::cout << "[Method A] Green Eye at pixel=(" << u << ", " << v << ")\n";
        std::cout << "           3D Position = (" << X << ", " << Y << ", " << z << ") m\n";
        std::cout << "           Distance    = " << distance_m << " m\n";

        cv::circle(img, cv::Point(u, v), 6, cv::Scalar(0, 255, 255), -1);
        cv::putText(img, "Z=" + std::to_string(distance_m).substr(0, 4) + "m",
                    cv::Point(u + 12, v - 12), cv::FONT_HERSHEY_SIMPLEX, 0.7,
                    cv::Scalar(0, 255, 255), 2);
    }

    // --- METHOD B: 6-DoF Pose Estimation (`solvePnP`) ---
    // 4 real 3D corners of a 0.20m x 0.20m target
    std::vector<cv::Point3f> object_corners = {
        cv::Point3f(-0.10f, -0.10f, 0.0f),
        cv::Point3f( 0.10f, -0.10f, 0.0f),
        cv::Point3f( 0.10f,  0.10f, 0.0f),
        cv::Point3f(-0.10f,  0.10f, 0.0f)
    };

    // Simulate where those 4 corners appear in camera pixels
    cv::Mat true_rvec = (cv::Mat_<double>(3, 1) << 0.1, -0.25, 0.05);
    cv::Mat true_tvec = (cv::Mat_<double>(3, 1) << -0.05, 0.0, 1.45);
    std::vector<cv::Point2f> pixel_corners;
    cv::projectPoints(object_corners, true_rvec, true_tvec, K, dist, pixel_corners);

    cv::Mat est_rvec, est_tvec;
    cv::solvePnP(object_corners, pixel_corners, K, dist, est_rvec, est_tvec);
    std::cout << "[Method B - solvePnP] Estimated tvec (X,Y,Z): " << est_tvec.t() << " m\n";

    // Draw 3D X(Red), Y(Green), Z(Blue) axes onto the eye
    std::vector<cv::Point3f> axes_3d = {
        cv::Point3f(0, 0, 0), cv::Point3f(0.10f, 0, 0),
        cv::Point3f(0, 0.10f, 0), cv::Point3f(0, 0, 0.10f)
    };
    std::vector<cv::Point2f> axes_2d;
    cv::projectPoints(axes_3d, est_rvec, est_tvec, K, dist, axes_2d);
    cv::line(img, axes_2d[0], axes_2d[1], cv::Scalar(0, 0, 255), 3);  // X = Red
    cv::line(img, axes_2d[0], axes_2d[2], cv::Scalar(0, 255, 0), 3);  // Y = Green
    cv::line(img, axes_2d[0], axes_2d[3], cv::Scalar(255, 0, 0), 3);  // Z = Blue

    cv::imwrite("/tmp/12_depth_pose.png", img);
    if (hasScreen()) {
        cv::imshow("Depth Distance + 3D Pose Axes", img);
        cv::waitKey(0);
    }

    return 0;
}

// ==============================================================
// File: 10_optical_flow.cpp
// Topic: Optical Flow — Tracking Pixel Motion (Simple Version)
// ==============================================================
//
// WHAT THIS PROGRAM DOES:
//   1. Loads `cyber_eye.jpg`.
//   2. Finds strong corner points (`goodFeaturesToTrack`).
//   3. Slides the image 10 steps (simulating camera panning) and tracks
//      every corner's motion using Lucas-Kanade Optical Flow (`calcOpticalFlowPyrLK`)!
// ==============================================================

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <opencv2/opencv.hpp>

bool hasScreen() {
    const char* display = std::getenv("DISPLAY");
    return (display != nullptr && display[0] != '\0');
}

// Helper: shift an image right by dx pixels and down by dy pixels
cv::Mat shiftImage(const cv::Mat& src, int dx, int dy) {
    cv::Mat M = (cv::Mat_<double>(2, 3) << 1, 0, dx, 0, 1, dy);
    cv::Mat dst;
    cv::warpAffine(src, dst, M, src.size());
    return dst;
}

int main(int argc, char** argv) {
    std::string image_path = DEFAULT_IMAGE_PATH;
    if (argc > 1) {
        image_path = argv[1];
    }

    cv::Mat base_img = cv::imread(image_path);
    if (base_img.empty()) {
        std::cout << "Could not open image: " << image_path << "\n";
        return 1;
    }

    // 1. Find up to 40 strong corners in Frame 0
    cv::Mat prev_gray;
    cv::cvtColor(base_img, prev_gray, cv::COLOR_BGR2GRAY);

    std::vector<cv::Point2f> prev_pts;
    cv::goodFeaturesToTrack(prev_gray, prev_pts, 40, 0.05, 15);
    std::cout << "Initial corners found: " << prev_pts.size() << "\n";

    // Blank canvas to draw green motion trails
    cv::Mat trails = cv::Mat::zeros(base_img.size(), base_img.type());
    cv::Mat output;

    // 2. Simulate 10 camera motion frames
    for (int step = 1; step <= 10; step++) {
        cv::Mat curr_img = shiftImage(base_img, step * 6, step * 2);
        cv::Mat curr_gray;
        cv::cvtColor(curr_img, curr_gray, cv::COLOR_BGR2GRAY);

        std::vector<cv::Point2f> next_pts;
        std::vector<uchar> found_status;
        std::vector<float> error;

        // Track where each corner moved from prev_gray -> curr_gray
        cv::calcOpticalFlowPyrLK(prev_gray, curr_gray, prev_pts, next_pts, found_status, error);

        std::vector<cv::Point2f> still_good;
        for (int i = 0; i < (int)prev_pts.size(); i++) {
            if (found_status[i] == 1) {
                cv::line(trails, prev_pts[i], next_pts[i], cv::Scalar(0, 255, 0), 2);
                still_good.push_back(next_pts[i]);
            }
        }

        cv::add(curr_img, trails, output);
        for (int i = 0; i < (int)still_good.size(); i++) {
            cv::circle(output, still_good[i], 4, cv::Scalar(0, 255, 255), -1);
        }

        prev_gray = curr_gray.clone();
        prev_pts = still_good;
    }

    std::cout << "Corners still tracked after 10 frames: " << prev_pts.size() << "\n";
    cv::imwrite("/tmp/10_optical_flow.png", output);

    if (hasScreen()) {
        cv::imshow("Optical Flow Motion Trails", output);
        cv::waitKey(0);
    }

    return 0;
}

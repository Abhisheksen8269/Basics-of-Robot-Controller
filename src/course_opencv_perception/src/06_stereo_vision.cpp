// ==============================================================
// File: 06_stereo_vision.cpp
// Topic: Stereo Vision Basics (Simple Version with cyber_eye.jpg)
// ==============================================================
//
// PHYSICAL ANALOGY:
//   Two cameras side-by-side (baseline B = 0.12 m):
//   - Near objects shift MORE between Left & Right images (big disparity `d`).
//   - Far objects shift LESS (small disparity `d`).
//   - Depth formula:  Z = (fx * B) / d
//
// WHAT THIS PROGRAM DOES:
//   Uses `cyber_eye.jpg` as a textured scene!
//   The outer circuits shift by 4 px (far), while the center eye shifts by 24 px (near).
//   `StereoBM` recovers the disparity and calculates depth `Z`!
// ==============================================================

#include <cstdlib>
#include <iostream>
#include <opencv2/opencv.hpp>

bool hasScreen() {
    const char* display = std::getenv("DISPLAY");
    return (display != nullptr && display[0] != '\0');
}

int main() {
    cv::Mat eye_gray = cv::imread(DEFAULT_IMAGE_PATH, cv::IMREAD_GRAYSCALE);
    if (eye_gray.empty()) {
        std::cout << "Could not open cyber_eye.jpg\n";
        return 1;
    }

    int w = eye_gray.cols;
    int h = eye_gray.rows;
    double fx = 400.0;       // Focal length (pixels)
    double baseline = 0.12;  // 12 cm between Left and Right cameras

    // 1. Build Left and Right stereo images from cyber_eye.jpg
    cv::Mat left_img = eye_gray.clone();
    cv::Mat right_img = cv::Mat::zeros(h, w, CV_8UC1);

    // Shift background left by 4 pixels (far wall)
    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w - 4; c++) {
            right_img.at<uchar>(r, c) = left_img.at<uchar>(r, c + 4);
        }
    }

    // Shift the center eye region left by 24 pixels (near object!)
    int box_w = 160;
    int box_h = 140;
    int box_x = (w / 2) - (box_w / 2);
    int box_y = (h / 2) - (box_h / 2);
    int true_disparity = 24;

    cv::Rect left_eye_box(box_x, box_y, box_w, box_h);
    cv::Rect right_eye_box(box_x - true_disparity, box_y, box_w, box_h);
    left_img(left_eye_box).copyTo(right_img(right_eye_box));

    // 2. Run OpenCV StereoBM (Block Matching)
    cv::Ptr<cv::StereoBM> stereo = cv::StereoBM::create(64, 15);
    cv::Mat raw_disp;
    stereo->compute(left_img, right_img, raw_disp);

    // StereoBM outputs numbers multiplied by 16, so divide by 16.0
    cv::Mat disp_float;
    raw_disp.convertTo(disp_float, CV_32F, 1.0 / 16.0);

    // 3. Check disparity near the eye ring and calculate Depth Z = (fx * B) / d
    float measured_d = disp_float.at<float>(h / 2, (w / 2) - 30);
    std::cout << "True disparity near eye     : " << true_disparity << " px\n";
    std::cout << "Measured disparity near eye : " << measured_d << " px\n";
    if (measured_d > 0.0f) {
        double depth = (fx * baseline) / measured_d;
        std::cout << "Estimated Depth Z = (fx*B)/d: " << depth << " m\n";
    }

    // Colorize disparity map so near = warm red/yellow, far = blue
    cv::Mat disp_vis, disp_color;
    cv::normalize(disp_float, disp_vis, 0, 255, cv::NORM_MINMAX, CV_8U);
    cv::applyColorMap(disp_vis, disp_color, cv::COLORMAP_JET);

    cv::imwrite("/tmp/06_stereo_left.png", left_img);
    cv::imwrite("/tmp/06_stereo_right.png", right_img);
    cv::imwrite("/tmp/06_disparity_map.png", disp_color);

    if (hasScreen()) {
        cv::imshow("1. Left Camera", left_img);
        cv::imshow("2. Right Camera", right_img);
        cv::imshow("3. Disparity Map (Red=Near, Blue=Far)", disp_color);
        cv::waitKey(0);
    }

    return 0;
}

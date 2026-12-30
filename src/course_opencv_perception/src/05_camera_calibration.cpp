// ==============================================================
// File: 05_camera_calibration.cpp
// Topic: Camera Calibration — Intrinsics & Extrinsics (Simple Version)
// ==============================================================
//
// SIMPLE IDEA:
//   - INTRINSICS (Inside camera):
//       `K` = focal length (fx, fy) and image center (cx, cy).
//       `D` = lens distortion numbers (curved fisheye/barrel effect).
//   - EXTRINSICS (Outside camera):
//       `rvec`, `tvec` = where the chessboard sits in 3D space relative to camera.
//
// WHAT THIS PROGRAM DOES:
//   1. Creates 5 tilted views of a chessboard.
//   2. Finds inner corners (`findChessboardCorners`) and runs `calibrateCamera`.
//   3. Uses `undistort()` on `cyber_eye.jpg` to show how lens correction works!
// ==============================================================

#include <cstdlib>
#include <iostream>
#include <vector>
#include <opencv2/opencv.hpp>

bool hasScreen() {
    const char* display = std::getenv("DISPLAY");
    return (display != nullptr && display[0] != '\0');
}

// Helper: draw a simple 8x6 black-and-white chessboard image
cv::Mat drawFlatChessboard() {
    cv::Mat board(480, 640, CV_8UC3, cv::Scalar(240, 240, 240));
    int sq = 60;  // 60x60 pixel squares
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 8; c++) {
            if ((r + c) % 2 == 0) {
                int x = 80 + c * sq;
                int y = 60 + r * sq;
                cv::rectangle(board, cv::Point(x, y), cv::Point(x + sq, y + sq),
                              cv::Scalar(20, 20, 20), -1);
            }
        }
    }
    return board;
}

int main() {
    const cv::Size board_size(7, 5);   // 7x5 inner corners
    const float square_size = 0.04f;   // 4 cm per square
    const cv::Size img_size(640, 480);

    // Real 3D coordinates of each inner corner on the flat chessboard (Z = 0)
    std::vector<cv::Point3f> real_corners;
    for (int r = 0; r < board_size.height; r++) {
        for (int c = 0; c < board_size.width; c++) {
            real_corners.push_back(cv::Point3f(c * square_size, r * square_size, 0.0f));
        }
    }

    // Create 5 slightly tilted views of the chessboard
    cv::Mat flat = drawFlatChessboard();
    std::vector<cv::Point2f> src_pts = {
        cv::Point2f(0, 0), cv::Point2f(640, 0), cv::Point2f(640, 480), cv::Point2f(0, 480)
    };
    double tilts[5][2] = { {0, 0}, {40, 20}, {-35, 30}, {25, -30}, {-30, -20} };

    std::vector<std::vector<cv::Point3f>> all_3d_points;
    std::vector<std::vector<cv::Point2f>> all_2d_points;
    cv::Mat sample_corners_img;

    for (int i = 0; i < 5; i++) {
        float dx = (float)tilts[i][0];
        float dy = (float)tilts[i][1];
        std::vector<cv::Point2f> dst_pts = {
            cv::Point2f(30 + dx, 20 + dy),
            cv::Point2f(610 - dx, 25 - dy),
            cv::Point2f(600 + dx, 460 - dy),
            cv::Point2f(40 - dx, 455 + dy)
        };

        cv::Mat H = cv::getPerspectiveTransform(src_pts, dst_pts);
        cv::Mat view;
        cv::warpPerspective(flat, view, H, img_size, cv::INTER_LINEAR,
                            cv::BORDER_CONSTANT, cv::Scalar(180, 180, 180));

        cv::Mat gray;
        cv::cvtColor(view, gray, cv::COLOR_BGR2GRAY);

        std::vector<cv::Point2f> corners;
        bool found = cv::findChessboardCorners(gray, board_size, corners);
        if (found) {
            all_3d_points.push_back(real_corners);
            all_2d_points.push_back(corners);
            if (i == 1) {
                sample_corners_img = view.clone();
                cv::drawChessboardCorners(sample_corners_img, board_size, corners, found);
            }
        }
    }

    // Run Calibration to find K (Intrinsics), D (Distortion), rvecs & tvecs (Extrinsics)
    cv::Mat K, D;
    std::vector<cv::Mat> rvecs, tvecs;
    double error = cv::calibrateCamera(all_3d_points, all_2d_points, img_size, K, D, rvecs, tvecs);

    std::cout << "Views calibrated  : " << all_2d_points.size() << "\n";
    std::cout << "Calibration error : " << error << " px\n";
    std::cout << "Camera Matrix K   :\n" << K << "\n";
    std::cout << "Distortion D      :\n" << D << "\n";

    // Demo: apply undistort() to cyber_eye.jpg using an example barrel distortion
    cv::Mat eye = cv::imread(DEFAULT_IMAGE_PATH);
    cv::Mat eye_undistorted;
    cv::Mat demo_K = (cv::Mat_<double>(3, 3) <<
        400.0, 0.0, eye.cols / 2.0,
        0.0, 400.0, eye.rows / 2.0,
        0.0, 0.0, 1.0);
    cv::Mat demo_D = (cv::Mat_<double>(1, 5) << -0.25, 0.05, 0.0, 0.0, 0.0);
    cv::undistort(eye, eye_undistorted, demo_K, demo_D);

    cv::imwrite("/tmp/05_chessboard_corners.png", sample_corners_img);
    cv::imwrite("/tmp/05_eye_undistorted.png", eye_undistorted);

    if (hasScreen()) {
        cv::imshow("1. Chessboard Corners", sample_corners_img);
        cv::imshow("2. Eye Image Undistorted", eye_undistorted);
        cv::waitKey(0);
    }

    return 0;
}

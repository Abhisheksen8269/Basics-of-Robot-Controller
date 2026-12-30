// ==============================================================
// File: 08_color_shape_detection.cpp
// Topic: Color & Shape Detection (Very Simple Version on cyber_eye.jpg)
// ==============================================================
//
// WHAT THIS PROGRAM DOES:
//   1. Converts `cyber_eye.jpg` from BGR -> HSV.
//   2. Uses `cv::inRange` to isolate ONLY the GREEN eye ring (Hue 35..85).
//   3. Uses `cv::inRange` to isolate ONLY the ORANGE/GOLD circuits (Hue 8..28).
//   4. Finds contours, counts polygon corners (`approxPolyDP`), and draws boxes!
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

int main(int argc, char** argv) {
    std::string image_path = DEFAULT_IMAGE_PATH;
    if (argc > 1) {
        image_path = argv[1];
    }

    cv::Mat img = cv::imread(image_path);
    if (img.empty()) {
        std::cout << "Could not open image: " << image_path << "\n";
        return 1;
    }

    // 1. Convert BGR -> HSV
    cv::Mat hsv;
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);

    // 2. Color Mask 1: Green Eye Ring (Hue between 35 and 85)
    cv::Mat green_mask;
    cv::inRange(hsv, cv::Scalar(35, 70, 60), cv::Scalar(85, 255, 255), green_mask);

    // Color Mask 2: Orange/Gold Glowing Circuits (Hue between 8 and 28)
    cv::Mat orange_mask;
    cv::inRange(hsv, cv::Scalar(8, 90, 90), cv::Scalar(28, 255, 255), orange_mask);

    // 3. Find contours on the Green Mask and label the shape
    std::vector<std::vector<cv::Point>> green_contours;
    cv::findContours(green_mask, green_contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    cv::Mat result = img.clone();
    for (int i = 0; i < (int)green_contours.size(); i++) {
        double area = cv::contourArea(green_contours[i]);
        if (area < 150.0) {
            continue;
        }

        // Approximate shape corners
        std::vector<cv::Point> corners;
        double perimeter = cv::arcLength(green_contours[i], true);
        cv::approxPolyDP(green_contours[i], corners, 0.03 * perimeter, true);

        std::string shape = "Shape";
        if (corners.size() == 3) {
            shape = "Triangle";
        } else if (corners.size() == 4) {
            shape = "Rectangle";
        } else if (corners.size() > 5) {
            shape = "Green Circle/Ring";
        }

        cv::Rect box = cv::boundingRect(green_contours[i]);
        cv::rectangle(result, box, cv::Scalar(0, 255, 0), 2);
        cv::putText(result, shape, cv::Point(box.x, box.y - 8),
                    cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 0), 2);

        std::cout << "Found Green Object: " << shape
                  << " | corners=" << corners.size() << " | area=" << area << "\n";
    }

    // Also draw a box around the biggest Orange circuit region
    std::vector<std::vector<cv::Point>> orange_contours;
    cv::findContours(orange_mask, orange_contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    int orange_count = 0;
    for (int i = 0; i < (int)orange_contours.size(); i++) {
        if (cv::contourArea(orange_contours[i]) > 1500.0) {
            orange_count = orange_count + 1;
            cv::Rect box = cv::boundingRect(orange_contours[i]);
            cv::rectangle(result, box, cv::Scalar(255, 255, 0), 2);
        }
    }
    std::cout << "Large Orange Circuit Regions found: " << orange_count << "\n";

    cv::imwrite("/tmp/08_green_mask.png", green_mask);
    cv::imwrite("/tmp/08_orange_mask.png", orange_mask);
    cv::imwrite("/tmp/08_detected_colors.png", result);

    if (hasScreen()) {
        cv::imshow("1. Green HSV Mask", green_mask);
        cv::imshow("2. Orange HSV Mask", orange_mask);
        cv::imshow("3. Color + Shape Detection", result);
        cv::waitKey(0);
    }

    return 0;
}

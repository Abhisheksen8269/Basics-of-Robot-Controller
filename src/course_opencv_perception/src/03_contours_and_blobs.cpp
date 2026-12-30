// ==============================================================
// File: 03_contours_and_blobs.cpp
// Topic: Contours & Blob Detection (Very Simple Version)
// ==============================================================
//
// WHAT IS HAPPENING HERE?
//   1. Thresholding turns `cyber_eye.jpg` into pure Black & White:
//      bright glowing circuits become WHITE (255), dark background becomes BLACK (0).
//   2. `findContours` finds the outlines of every white island!
//   3. We ignore tiny specks (`area < 500`) and draw green boxes on big ones.
//   4. `SimpleBlobDetector` searches specifically for round circular blobs!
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

    // 1. Convert to grayscale, then threshold (pixels > 140 become 255 white)
    cv::Mat gray, binary;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);
    cv::threshold(gray, binary, 140, 255, cv::THRESH_BINARY);

    // 2. Find all contours (vector = a resizable list of points)
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(binary, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    std::cout << "Total contours found: " << contours.size() << "\n";

    // 3. Draw only BIG contours (skip tiny sparks with area < 500)
    cv::Mat contour_img = img.clone();
    int big_count = 0;

    for (int i = 0; i < (int)contours.size(); i++) {
        double area = cv::contourArea(contours[i]);
        if (area < 500.0) {
            continue;  // Too small, skip!
        }

        big_count = big_count + 1;
        cv::Rect box = cv::boundingRect(contours[i]);
        cv::drawContours(contour_img, contours, i, cv::Scalar(0, 255, 0), 2);
        cv::rectangle(contour_img, box, cv::Scalar(255, 255, 0), 2);
    }
    std::cout << "Big contours (area >= 500): " << big_count << "\n";

    // 4. Blob Detector: smooth slightly first, then find round dark blobs (like the pupil!)
    cv::Mat smooth_gray;
    cv::GaussianBlur(gray, smooth_gray, cv::Size(7, 7), 2.0);

    cv::SimpleBlobDetector::Params params;
    params.filterByColor = true;
    params.blobColor = 0;            // 0 = look for dark circles (like the pupil)
    params.filterByArea = true;
    params.minArea = 300.0f;
    params.maxArea = 50000.0f;
    params.filterByCircularity = true;
    params.minCircularity = 0.50f;
    params.filterByConvexity = false;
    params.filterByInertia = false;

    cv::Ptr<cv::SimpleBlobDetector> detector = cv::SimpleBlobDetector::create(params);
    std::vector<cv::KeyPoint> blobs;
    detector->detect(smooth_gray, blobs);
    std::cout << "Round blobs detected: " << blobs.size() << "\n";

    cv::Mat blob_img;
    cv::drawKeypoints(img, blobs, blob_img, cv::Scalar(0, 0, 255),
                      cv::DrawMatchesFlags::DRAW_RICH_KEYPOINTS);

    cv::imwrite("/tmp/03_binary.png", binary);
    cv::imwrite("/tmp/03_contours.png", contour_img);
    cv::imwrite("/tmp/03_blobs.png", blob_img);

    if (hasScreen()) {
        cv::imshow("1. Binary Threshold", binary);
        cv::imshow("2. Big Contours + Boxes", contour_img);
        cv::imshow("3. Blob Detection", blob_img);
        cv::waitKey(0);
    }

    return 0;
}

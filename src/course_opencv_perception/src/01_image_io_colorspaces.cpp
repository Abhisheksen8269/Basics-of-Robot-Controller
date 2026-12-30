// ==============================================================
// File: 01_image_io_colorspaces.cpp
// Topic: Image I/O & Color Spaces (Very Simple Version)
// ==============================================================
//
// WHAT IS AN IMAGE IN OPENCV?
//   An image is a 2D table of pixels stored in `cv::Mat`.
//   - `img.cols`     = width  (how many pixels left-to-right)
//   - `img.rows`     = height (how many pixels top-to-bottom)
//   - `img.channels()` = 3 for color (Blue, Green, Red), 1 for grayscale.
//   IMPORTANT: OpenCV uses BGR order (Blue, Green, Red), NOT RGB!
// ==============================================================

#include <cstdlib>
#include <iostream>
#include <string>
#include <opencv2/opencv.hpp>


// Small helper: only open a popup window if a screen/desktop is attached
bool hasScreen() {
    const char* display = std::getenv("DISPLAY");
    return (display != nullptr && display[0] != '\0');
}

int main(int argc, char** argv) {
    // 1. Choose image path: use terminal argument if given, else our cyber_eye.jpg
    std::string image_path = DEFAULT_IMAGE_PATH;
    if (argc > 1) {
        image_path = argv[1];
    }

    // 2. Read the color image from disk
    cv::Mat img = cv::imread(image_path);
    if (img.empty()) {
        std::cout << "Could not open image: " << image_path << "\n";
        return 1;
    }

    // 3. Print size of the image
    std::cout << "Loaded image : " << image_path << "\n";
    std::cout << "Width (cols) : " << img.cols << " px\n";
    std::cout << "Height (rows): " << img.rows << " px\n";
    std::cout << "Channels     : " << img.channels() << "\n";

    // 4. Read the center pixel's (B, G, R) color values
    int mid_row = img.rows / 2;
    int mid_col = img.cols / 2;
    cv::Vec3b pixel = img.at<cv::Vec3b>(mid_row, mid_col);

    int blue  = pixel[0];
    int green = pixel[1];
    int red   = pixel[2];
    std::cout << "Center pixel BGR = (" << blue << ", " << green << ", " << red << ")\n";

    // 5. Convert BGR -> Grayscale (1 channel) and BGR -> HSV (Hue, Saturation, Value)
    cv::Mat gray;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);

    cv::Mat hsv;
    cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);

    // 6. Save results to /tmp so you can inspect them anytime
    cv::imwrite("/tmp/01_original_bgr.png", img);
    cv::imwrite("/tmp/01_grayscale.png", gray);
    cv::imwrite("/tmp/01_hsv.png", hsv);
    std::cout << "Saved /tmp/01_original_bgr.png, /tmp/01_grayscale.png, /tmp/01_hsv.png\n";

    // 7. Show windows on screen
    if (hasScreen()) {
        cv::imshow("1. Original (BGR)", img);
        cv::imshow("2. Grayscale", gray);
        cv::imshow("3. HSV", hsv);
        std::cout << "Press any key in the image window to close...\n";
        cv::waitKey(0);
    }

    return 0;
}

// ==============================================================
// File: 02_filtering_and_edges.cpp
// Topic: Filtering & Edge Detection (Very Simple Version)
// ==============================================================
//
// WHAT IS HAPPENING HERE?
//   1. Load `cyber_eye.jpg` in grayscale (edge detectors work on brightness).
//   2. Blur the image (`GaussianBlur` & `medianBlur`) to smooth tiny noise.
//   3. Find brightness jumps:
//      - `Sobel` = horizontal & vertical edge strength.
//      - `Canny` = clean 1-pixel outlines of the glowing circuits & eye!
// ==============================================================


#include <cstdlib>
#include <iostream>
#include <string>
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

    // 1. Load directly as Grayscale (1 channel: 0=black to 255=white)
    cv::Mat gray = cv::imread(image_path, cv::IMREAD_GRAYSCALE);
    if (gray.empty()) {
        std::cout << "Could not open image: " << image_path << "\n";
        return 1;
    }

    // 2. Smooth the image using two common filters
    cv::Mat gaussian_blur;
    cv::GaussianBlur(gray, gaussian_blur, cv::Size(5, 5), 1.5);  // 5x5 soft blur

    cv::Mat median_blur;
    cv::medianBlur(gray, median_blur, 5);  // Great for removing tiny dot noise

    // 3. Sobel edge detection (X direction + Y direction)
    cv::Mat sobel_x, sobel_y;
    cv::Sobel(gaussian_blur, sobel_x, CV_16S, 1, 0, 3);  // Vertical edges
    cv::Sobel(gaussian_blur, sobel_y, CV_16S, 0, 1, 3);  // Horizontal edges

    // Convert signed 16-bit numbers back to normal 0-255 image pixels
    cv::Mat abs_x, abs_y, sobel_total;
    cv::convertScaleAbs(sobel_x, abs_x);
    cv::convertScaleAbs(sobel_y, abs_y);
    cv::addWeighted(abs_x, 0.5, abs_y, 0.5, 0, sobel_total);

    // 4. Canny edge detection (low_threshold = 60, high_threshold = 180)
    cv::Mat edges_raw, edges_smooth;
    cv::Canny(gray, edges_raw, 60, 180);
    cv::Canny(gaussian_blur, edges_smooth, 60, 180);

    // 5. Save results
    cv::imwrite("/tmp/02_gray.png", gray);
    cv::imwrite("/tmp/02_gaussian_blur.png", gaussian_blur);
    cv::imwrite("/tmp/02_sobel_edges.png", sobel_total);
    cv::imwrite("/tmp/02_canny_edges.png", edges_smooth);
    std::cout << "Saved /tmp/02_*.png results!\n";

    if (hasScreen()) {
        cv::imshow("1. Grayscale Eye", gray);
        cv::imshow("2. Gaussian Blur (5x5)", gaussian_blur);
        cv::imshow("3. Sobel Edges", sobel_total);
        cv::imshow("4. Canny Edges (Raw)", edges_raw);
        cv::imshow("5. Canny Edges (After Blur)", edges_smooth);
        cv::waitKey(0);
    }

    return 0;
}

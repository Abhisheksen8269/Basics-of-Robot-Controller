// ==============================================================
// File: 09_features_orb_sift.cpp
// Topic: Feature Detection & Matching — ORB & SIFT (Simple Version)
// ==============================================================
//
// WHAT THIS PROGRAM DOES:
//   1. Loads `cyber_eye.jpg` as Image 1.
//   2. Rotates it by 20 degrees as Image 2 (simulating camera rotation).
//   3. Uses ORB and SIFT to find distinct corners ("keypoints") and match them!
// ==============================================================

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <opencv2/opencv.hpp>

bool hasScreen() {
    const char* display = std::getenv("DISPLAY");
    return (display != nullptr && display[0] != '\0');
}

// Simple comparison function for sorting matches (smallest distance = best match)
bool isBetterMatch(const cv::DMatch& a, const cv::DMatch& b) {
    return a.distance < b.distance;
}

int main(int argc, char** argv) {
    std::string image_path = DEFAULT_IMAGE_PATH;
    if (argc > 1) {
        image_path = argv[1];
    }

    cv::Mat img1 = cv::imread(image_path, cv::IMREAD_GRAYSCALE);
    if (img1.empty()) {
        std::cout << "Could not open image: " << image_path << "\n";
        return 1;
    }

    // Create Image 2 by rotating Image 1 by 20 degrees & shrinking slightly (0.9x)
    cv::Point2f center(img1.cols / 2.0f, img1.rows / 2.0f);
    cv::Mat rotation_matrix = cv::getRotationMatrix2D(center, 20.0, 0.9);
    cv::Mat img2;
    cv::warpAffine(img1, img2, rotation_matrix, img1.size());

    // --- PART 1: ORB (Fast binary features, great for real-time SLAM) ---
    cv::Ptr<cv::ORB> orb = cv::ORB::create(300);
    std::vector<cv::KeyPoint> kp1_orb, kp2_orb;
    cv::Mat desc1_orb, desc2_orb;

    orb->detectAndCompute(img1, cv::noArray(), kp1_orb, desc1_orb);
    orb->detectAndCompute(img2, cv::noArray(), kp2_orb, desc2_orb);

    cv::BFMatcher orb_matcher(cv::NORM_HAMMING, true);
    std::vector<cv::DMatch> orb_matches;
    orb_matcher.match(desc1_orb, desc2_orb, orb_matches);

    // Keep top 25 closest matches
    std::sort(orb_matches.begin(), orb_matches.end(), isBetterMatch);
    if (orb_matches.size() > 25) {
        orb_matches.resize(25);
    }

    cv::Mat orb_vis;
    cv::drawMatches(img1, kp1_orb, img2, kp2_orb, orb_matches, orb_vis);
    std::cout << "[ORB] Keypoints=(" << kp1_orb.size() << ", " << kp2_orb.size()
              << "), Top matches drawn=" << orb_matches.size() << "\n";

    // --- PART 2: SIFT (Scale-invariant features, very accurate) ---
    cv::Ptr<cv::SIFT> sift = cv::SIFT::create(300);
    std::vector<cv::KeyPoint> kp1_sift, kp2_sift;
    cv::Mat desc1_sift, desc2_sift;

    sift->detectAndCompute(img1, cv::noArray(), kp1_sift, desc1_sift);
    sift->detectAndCompute(img2, cv::noArray(), kp2_sift, desc2_sift);

    cv::BFMatcher sift_matcher(cv::NORM_L2);
    std::vector<std::vector<cv::DMatch>> knn_matches;
    sift_matcher.knnMatch(desc1_sift, desc2_sift, knn_matches, 2);

    // Keep only matches where best match is clearly better than 2nd-best match
    std::vector<cv::DMatch> good_sift;
    for (int i = 0; i < (int)knn_matches.size(); i++) {
        if (knn_matches[i].size() == 2 &&
            knn_matches[i][0].distance < 0.75f * knn_matches[i][1].distance) {
            good_sift.push_back(knn_matches[i][0]);
        }
    }

    cv::Mat sift_vis;
    cv::drawMatches(img1, kp1_sift, img2, kp2_sift, good_sift, sift_vis);
    std::cout << "[SIFT] Keypoints=(" << kp1_sift.size() << ", " << kp2_sift.size()
              << "), Good matches drawn=" << good_sift.size() << "\n";

    cv::imwrite("/tmp/09_orb_matches.png", orb_vis);
    cv::imwrite("/tmp/09_sift_matches.png", sift_vis);

    if (hasScreen()) {
        cv::imshow("1. ORB Feature Matches", orb_vis);
        cv::imshow("2. SIFT Feature Matches", sift_vis);
        cv::waitKey(0);
    }

    return 0;
}

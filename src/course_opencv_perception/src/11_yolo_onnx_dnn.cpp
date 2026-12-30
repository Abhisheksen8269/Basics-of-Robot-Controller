// ==============================================================
// File: 11_yolo_onnx_dnn.cpp
// Topic: Lightweight ML Detection — YOLO / ONNX (Simple Version)
// ==============================================================
//
// THE 4-STEP YOLO PIPELINE IN OPENCV:
//   1. Load ONNX model      : cv::dnn::readNetFromONNX("yolov8n.onnx")
//   2. Image -> Tensor Blob : cv::dnn::blobFromImage(...)
//   3. Forward Pass         : net.forward(outputs, ...)
//   4. Clean Duplicate Boxes: cv::dnn::NMSBoxes(...)
//
// USAGE:
//   - Without args: Demonstrates blobFromImage + NMSBoxes right on cyber_eye.jpg!
//   - With args   : 11_yolo_onnx_dnn <model.onnx> [image.jpg]
// ==============================================================

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <opencv2/dnn.hpp>
#include <opencv2/opencv.hpp>

bool hasScreen() {
    const char* display = std::getenv("DISPLAY");
    return (display != nullptr && display[0] != '\0');
}

void runSimpleNmsDemo() {
    std::cout << "[Demo Mode] Pass <model.onnx> to run real YOLO inference.\n";
    std::cout << "Running built-in blobFromImage + NMSBoxes demo on cyber_eye.jpg...\n";

    cv::Mat img = cv::imread(DEFAULT_IMAGE_PATH);
    if (img.empty()) {
        img = cv::Mat(360, 640, CV_8UC3, cv::Scalar(40, 40, 40));
    }

    // Step 2: Convert image -> 4D AI tensor [1, 3, 640, 640], values scaled 0..1
    cv::Mat blob = cv::dnn::blobFromImage(
        img, 1.0 / 255.0, cv::Size(640, 640), cv::Scalar(), true, false);
    std::cout << "Tensor blob shape: ["
              << blob.size[0] << ", " << blob.size[1] << ", "
              << blob.size[2] << ", " << blob.size[3] << "]\n";

    // Step 4: Simulate overlapping YOLO raw boxes around the center eye & chip
    int cx = img.cols / 2;
    int cy = img.rows / 2;
    std::vector<cv::Rect> raw_boxes = {
        cv::Rect(cx - 95, cy - 80, 140, 140),  // confidence 0.72
        cv::Rect(cx - 90, cy - 75, 130, 130),  // confidence 0.94 (best!)
        cv::Rect(cx - 82, cy - 68, 120, 120),  // confidence 0.65
        cv::Rect(img.cols - 110, 40, 80, 110)  // separate chip box, confidence 0.88
    };
    std::vector<float> scores = {0.72f, 0.94f, 0.65f, 0.88f};

    cv::Mat before_nms = img.clone();
    for (int i = 0; i < (int)raw_boxes.size(); i++) {
        cv::rectangle(before_nms, raw_boxes[i], cv::Scalar(0, 0, 255), 2);
    }

    // Non-Maximum Suppression keeps ONLY the strongest non-overlapping boxes!
    std::vector<int> keep;
    cv::dnn::NMSBoxes(raw_boxes, scores, 0.50f, 0.45f, keep);
    std::cout << "Boxes before NMS: " << raw_boxes.size()
              << " -> Boxes after NMS: " << keep.size() << "\n";

    cv::Mat after_nms = img.clone();
    for (int i = 0; i < (int)keep.size(); i++) {
        int idx = keep[i];
        cv::rectangle(after_nms, raw_boxes[idx], cv::Scalar(0, 255, 0), 3);
        cv::putText(after_nms, "Conf " + std::to_string(scores[idx]).substr(0, 4),
                    cv::Point(raw_boxes[idx].x, raw_boxes[idx].y - 6),
                    cv::FONT_HERSHEY_SIMPLEX, 0.55, cv::Scalar(0, 255, 0), 2);
    }

    cv::imwrite("/tmp/11_before_nms.png", before_nms);
    cv::imwrite("/tmp/11_after_nms.png", after_nms);

    if (hasScreen()) {
        cv::imshow("Before NMS (Red = Duplicates)", before_nms);
        cv::imshow("After NMS (Green = Final)", after_nms);
        cv::waitKey(0);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        runSimpleNmsDemo();
        return 0;
    }

    std::string model_path = argv[1];
    std::string img_path = (argc > 2) ? argv[2] : DEFAULT_IMAGE_PATH;

    cv::Mat img = cv::imread(img_path);
    if (img.empty()) {
        std::cout << "Could not open image: " << img_path << "\n";
        return 1;
    }

    // 1. Load ONNX network
    cv::dnn::Net net = cv::dnn::readNetFromONNX(model_path);

    // 2. Preprocess image -> blob
    cv::Mat blob = cv::dnn::blobFromImage(
        img, 1.0 / 255.0, cv::Size(640, 640), cv::Scalar(), true, false);
    net.setInput(blob);

    // 3. Forward pass
    std::vector<cv::Mat> outputs;
    net.forward(outputs, net.getUnconnectedOutLayersNames());

    cv::Mat out = outputs[0];
    int rows = out.size[1];
    int cols = out.size[2];
    if (rows < cols) {
        out = out.reshape(1, rows);
        cv::transpose(out, out);
    } else {
        out = out.reshape(1, rows);
    }

    float scale_x = (float)img.cols / 640.0f;
    float scale_y = (float)img.rows / 640.0f;
    std::vector<cv::Rect> boxes;
    std::vector<float> scores;
    std::vector<int> class_ids;

    for (int i = 0; i < out.rows; i++) {
        cv::Mat class_scores = out.row(i).colRange(4, out.cols);
        cv::Point best_class;
        double best_score = 0.0;
        cv::minMaxLoc(class_scores, nullptr, &best_score, nullptr, &best_class);

        if (best_score > 0.45) {
            float cx = out.at<float>(i, 0) * scale_x;
            float cy = out.at<float>(i, 1) * scale_y;
            float w = out.at<float>(i, 2) * scale_x;
            float h = out.at<float>(i, 3) * scale_y;
            boxes.push_back(cv::Rect((int)(cx - w / 2), (int)(cy - h / 2), (int)w, (int)h));
            scores.push_back((float)best_score);
            class_ids.push_back(best_class.x);
        }
    }

    // 4. Remove duplicate boxes with NMS
    std::vector<int> keep;
    cv::dnn::NMSBoxes(boxes, scores, 0.45f, 0.45f, keep);
    std::cout << "ONNX detections kept: " << keep.size() << "\n";

    for (int i = 0; i < (int)keep.size(); i++) {
        int idx = keep[i];
        cv::rectangle(img, boxes[idx], cv::Scalar(0, 255, 0), 2);
    }

    cv::imwrite("/tmp/11_yolo_result.png", img);
    if (hasScreen()) {
        cv::imshow("YOLO ONNX Detections", img);
        cv::waitKey(0);
    }
    return 0;
}

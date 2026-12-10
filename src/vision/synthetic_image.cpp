#include "vision/synthetic_image.h"

#include <opencv2/imgproc.hpp>

// 白底 + 深色缺陷 + 一个浅灰方块（阈值 128 时可能漏检）
cv::Mat makeSyntheticImage() {
    cv::Mat image(480, 640, CV_8UC3, cv::Scalar(235, 235, 235));

    cv::circle(image, cv::Point(160, 160), 40, cv::Scalar(30, 30, 30), cv::FILLED);
    cv::circle(image, cv::Point(360, 220), 25, cv::Scalar(30, 30, 30), cv::FILLED);
    cv::rectangle(image, cv::Rect(420, 300, 120, 80), cv::Scalar(30, 30, 30), cv::FILLED);
    cv::rectangle(image, cv::Rect(80, 340, 100, 60), cv::Scalar(200, 200, 200), cv::FILLED);

    return image;
}
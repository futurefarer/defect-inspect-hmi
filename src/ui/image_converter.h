#ifndef VISION_STATION_IMAGE_CONVERTER_H
#define VISION_STATION_IMAGE_CONVERTER_H

#include <QImage>
#include <opencv2/core.hpp>

QImage matToQImage(const cv::Mat& mat);

#endif
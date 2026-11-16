#pragma once
#include <QImage>
#include <opencv2/core.hpp>

// Converts an OpenCV image (8 bit) to a QImage. Returns a null image if unsupported.
QImage matToQImage(const cv::Mat& mat);
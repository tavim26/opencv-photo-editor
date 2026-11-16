#include "ImageConversion.hpp"

QImage matToQImage(const cv::Mat& mat) {

    if (mat.empty())
    {
        return QImage();
    }

    QImage::Format format;

    if (mat.type() == CV_8UC3)
    {
        format = QImage::Format_BGR888;
    }
    else if (mat.type() == CV_8UC1)
    {
        format = QImage::Format_Grayscale8;
    }
    else if (mat.type() == CV_8UC4)
    {
        format = QImage::Format_ARGB32;  // same byte order as B, G, R, A
    }
    else
    {
        return QImage();
    }

    QImage view(mat.data, mat.cols, mat.rows, static_cast<int>(mat.step), format);

    return view.copy();
}
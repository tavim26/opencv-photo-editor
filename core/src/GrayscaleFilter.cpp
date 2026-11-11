
#include "photonflow/GrayscaleFilter.hpp"
#include <opencv2/imgproc.hpp>

namespace photonflow {

cv::Mat GrayscaleFilter::apply(const cv::Mat& input) const {
    // Already single channel: return an independent copy so the caller
    // never shares a pixel buffer with the input.
    if (input.channels() == 1) {
        return input.clone();
    }

    // Pick the conversion code based on the channel layout (BGR or BGRA).
    const int toGrayCode =
        (input.channels() == 4) ? cv::COLOR_BGRA2GRAY : cv::COLOR_BGR2GRAY;

    cv::Mat gray;
    cv::cvtColor(input, gray, toGrayCode);

    cv::Mat output;
    cv::cvtColor(gray, output, cv::COLOR_GRAY2BGR);
    return output;
}

}  // namespace photonflow


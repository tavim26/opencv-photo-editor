#include "photonflow/CannyFilter.hpp"

#include <algorithm>
#include <opencv2/imgproc.hpp>

namespace photonflow {

namespace {

constexpr const char* kLowKey = "low";
constexpr const char* kHighKey = "high";

}  // namespace

CannyFilter::CannyFilter(double lowThreshold, double highThreshold) {
    addParameter(FilterParameter(kLowKey, "Low threshold",
                                 lowThreshold, 0.0, 500.0, 50.0));
    addParameter(FilterParameter(kHighKey, "High threshold",
                                 highThreshold, 0.0, 500.0, 150.0));
}

    cv::Mat CannyFilter::apply(const cv::Mat& input) const {
    const double first = parameterValue(kLowKey);
    const double second = parameterValue(kHighKey);
    const double low = std::min(first, second);
    const double high = std::max(first, second);

    // Canny needs a single-channel image, so convert to gray first.
    cv::Mat gray;
    if (input.channels() == 4)
    {
        cv::cvtColor(input, gray, cv::COLOR_BGRA2GRAY);
    }
    else if (input.channels() == 3)
    {
        cv::cvtColor(input, gray, cv::COLOR_BGR2GRAY);
    }
    else
    {
        gray = input;  // already single channel
    }

    cv::Mat edges;
    cv::Canny(gray, edges, low, high);

    // Convert back to 3 channels so the next filter gets the same layout.
    cv::Mat output;
    cv::cvtColor(edges, output, cv::COLOR_GRAY2BGR);
    return output;
}

}  // namespace photonflow
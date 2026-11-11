#include "photonflow/CannyFilter.hpp"
#include <opencv2/imgproc.hpp>

namespace photonflow {

CannyFilter::CannyFilter(double low, double high) : low_(low), high_(high) {}

cv::Mat CannyFilter::apply(const cv::Mat& input) const {
    cv::Mat gray, edges, output;

    if (input.channels() == 3) 
    {
        cv::cvtColor(input, gray, cv::COLOR_BGR2GRAY);
    } 
    else 
    {
        gray = input;
    }
    cv::Canny(gray, edges, low_, high_);
    cv::cvtColor(edges, output, cv::COLOR_GRAY2BGR);
    return output;
}

}  // namespace photonflow
#include "photonflow/BlurFilter.hpp"
#include <opencv2/imgproc.hpp>

namespace photonflow {

BlurFilter::BlurFilter(double sigma) : sigma_(sigma) {}

cv::Mat BlurFilter::apply(const cv::Mat& input) const {
    cv::Mat output;
    
    cv::GaussianBlur(input, output, cv::Size(0, 0), sigma_);
    return output;
}

}  // namespace photonflow
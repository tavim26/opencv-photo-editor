#include "photonflow/BrightnessFilter.hpp"

namespace photonflow {

BrightnessFilter::BrightnessFilter(double offset, double contrast)
    : offset_(offset), contrast_(contrast) {}

cv::Mat BrightnessFilter::apply(const cv::Mat& input) const {
    cv::Mat output;
    // out = saturate(in * contrast + offset); -1 = același tip ca input
    input.convertTo(output, -1, contrast_, offset_);
    return output;
}

}  // namespace photonflow
#include "photonflow/BrightnessFilter.hpp"

namespace photonflow {

namespace {

constexpr const char* kOffsetKey = "offset";
constexpr const char* kContrastKey = "contrast";

}  // namespace

BrightnessFilter::BrightnessFilter(double offset, double contrast) {
    addParameter(FilterParameter(kOffsetKey, "Brightness",
                                 offset, -255.0, 255.0, 0.0));
    addParameter(FilterParameter(kContrastKey, "Contrast",
                                 contrast, 0.0, 3.0, 1.0));
}

cv::Mat BrightnessFilter::apply(const cv::Mat& input) const {
    const double offset = parameterValue(kOffsetKey);
    const double contrast = parameterValue(kContrastKey);

    cv::Mat output;
    // output = saturate(input * contrast + offset)
    // The target type -1 means "same type as the input".
    input.convertTo(output, -1, contrast, offset);
    return output;
}

}  // namespace photonflow
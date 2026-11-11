#include "photonflow/BlurFilter.hpp"

#include <opencv2/imgproc.hpp>

namespace photonflow {

namespace {

constexpr const char* kSigmaKey = "sigma";

constexpr double kMinSigmaPixels = 0.1;

}  // namespace

BlurFilter::BlurFilter(double sigmaPercent) {
    // Order: key, label, initial value, min, max, default.
    addParameter(FilterParameter(kSigmaKey, "Sigma (% of width)", sigmaPercent, 0.0, 2.0, 0.15));
}

cv::Mat BlurFilter::apply(const cv::Mat& input) const {

    const double sigmaPercent = parameterValue(kSigmaKey);

    // Convert the percentage to pixels using the width of this image.
    const double imageWidth = static_cast<double>(input.cols);
    const double sigmaPixels = (sigmaPercent / 100.0) * imageWidth;

    if (sigmaPixels < kMinSigmaPixels) 
    {
        return input.clone();  // nothing to blur
    }

    cv::Mat output;
    // Size(0, 0): OpenCV computes the kernel size from sigma.
    cv::GaussianBlur(input, output, cv::Size(0, 0), sigmaPixels);
    return output;
}

}  // namespace photonflow
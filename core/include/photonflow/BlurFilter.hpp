#pragma once
#include "photonflow/IFilter.hpp"

namespace photonflow {

class BlurFilter : public IFilter {
public:
    // sigmaPercent is the blur strength as a percentage of the image width.
    explicit BlurFilter(double sigmaPercent = 0.15);

    cv::Mat apply(const cv::Mat& input) const override;
    std::string name() const override { return "Gaussian Blur"; }

    std::string typeId() const override { return "blur"; }

    std::unique_ptr<IFilter> clone() const override { return std::make_unique<BlurFilter>(*this); }


};

}  // namespace photonflow
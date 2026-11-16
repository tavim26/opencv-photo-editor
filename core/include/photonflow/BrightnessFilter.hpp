#pragma once
#include "photonflow/IFilter.hpp"

namespace photonflow {

class BrightnessFilter : public IFilter {
public:
    // offset: value added to every channel, range [-255, 255]
    // contrast: multiplication factor, 1.0 means unchanged
    explicit BrightnessFilter(double offset = 0.0, double contrast = 1.0);

    cv::Mat apply(const cv::Mat& input) const override;
    std::string name() const override { return "Brightness/Contrast"; }

    std::string typeId() const override { return "brightness"; }

    std::unique_ptr<IFilter> clone() const override { return std::make_unique<BrightnessFilter>(*this); }


};

}  // namespace photonflow
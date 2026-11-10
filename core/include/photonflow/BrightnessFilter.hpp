#pragma once
#include "photonflow/IFilter.hpp"

namespace photonflow {

class BrightnessFilter : public IFilter {
public:
    explicit BrightnessFilter(double offset = 0.0, double contrast = 1.0);

    cv::Mat apply(const cv::Mat& input) const override;
    std::string name() const override { return "Brightness/Contrast"; }

    void setOffset(double o) { offset_ = o; }
    void setContrast(double c) { contrast_ = c; }

private:
    double offset_;
    double contrast_;
};

}  // namespace photonflow
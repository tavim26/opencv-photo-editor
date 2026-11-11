#pragma once
#include "photonflow/IFilter.hpp"

namespace photonflow {

class CannyFilter : public IFilter {
public:
    CannyFilter(double lowThreshold = 50.0, double highThreshold = 150.0);

    cv::Mat apply(const cv::Mat& input) const override;
    std::string name() const override { return "Canny Edges"; }
};

}  // namespace photonflow
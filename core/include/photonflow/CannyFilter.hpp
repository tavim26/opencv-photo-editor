#pragma once
#include "photonflow/IFilter.hpp"

namespace photonflow {

class CannyFilter : public IFilter {
public:
    CannyFilter(double low = 50.0, double high = 150.0);

    cv::Mat apply(const cv::Mat& input) const override;
    std::string name() const override { return "Canny Edges"; }

    void setThresholds(double low, double high) { low_ = low; high_ = high; }

private:
    double low_;
    double high_;
};

}  // namespace photonflow
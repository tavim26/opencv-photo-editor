#pragma once
#include "photonflow/IFilter.hpp"

namespace photonflow {

class BlurFilter : public IFilter {
public:
    explicit BlurFilter(double sigma = 2.0);

    cv::Mat apply(const cv::Mat& input) const override;
    std::string name() const override { return "Gaussian Blur"; }

    void setSigma(double sigma) { sigma_ = sigma; }
    double sigma() const { return sigma_; }

private:
    double sigma_;
};

}  // namespace photonflow
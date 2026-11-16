#pragma once
#include "photonflow/IFilter.hpp"

namespace photonflow {

class GrayscaleFilter : public IFilter {
public:
    cv::Mat apply(const cv::Mat& input) const override;
    std::string name() const override { return "Grayscale"; }

    std::string typeId() const override { return "grayscale"; }

    std::unique_ptr<IFilter> clone() const override { return std::make_unique<GrayscaleFilter>(*this); }


};

}  // namespace photonflow
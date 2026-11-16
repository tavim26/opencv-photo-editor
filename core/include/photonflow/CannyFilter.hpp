#pragma once
#include "photonflow/IFilter.hpp"

namespace photonflow {

    class CannyFilter : public IFilter {
    public:
        explicit CannyFilter(double lowThreshold = 50.0, double highThreshold = 150.0);

        cv::Mat apply(const cv::Mat& input) const override;
        std::string name() const override { return "Canny Edges"; }

        std::string typeId() const override { return "canny"; }

        std::unique_ptr<IFilter> clone() const override { return std::make_unique<CannyFilter>(*this); }


    };

}  // namespace photonflow
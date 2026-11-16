#pragma once
#include "photonflow/IFilter.hpp"

namespace photonflow {

    // Blurs by averaging each pixel with its neighbours.
    class BoxBlurFilter : public IFilter {
    public:
        explicit BoxBlurFilter(double radius = 2.0);

        cv::Mat apply(const cv::Mat& input) const override;
        std::string name() const override { return "Box Blur"; }

        std::string typeId() const override { return "box_blur"; }

        std::unique_ptr<IFilter> clone() const override { return std::make_unique<BoxBlurFilter>(*this); }


    };

}  // namespace photonflow
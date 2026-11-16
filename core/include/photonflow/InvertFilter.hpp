#pragma once
#include "photonflow/IFilter.hpp"

namespace photonflow {

    // Turns every color into its opposite (a negative image).
    class InvertFilter : public IFilter {
    public:
        cv::Mat apply(const cv::Mat& input) const override;
        std::string name() const override { return "Invert"; }

        std::string typeId() const override { return "invert"; }

        std::unique_ptr<IFilter> clone() const override { return std::make_unique<InvertFilter>(*this); }
    };

}  // namespace photonflow
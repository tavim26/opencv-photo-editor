#pragma once
#include <opencv2/core.hpp>
#include <string>

namespace photonflow {

class IFilter {
public:
    virtual ~IFilter() = default;  

    virtual cv::Mat apply(const cv::Mat& input) const = 0;
    virtual std::string name() const = 0;

    bool enabled() const { return enabled_; }
    void setEnabled(bool e) { enabled_ = e; }

private:
    bool enabled_ = true;
};

}  // namespace photonflow
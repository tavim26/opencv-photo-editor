#pragma once
#include "photonflow/IFilter.hpp"
#include <memory>
#include <vector>

namespace photonflow {

class Pipeline {
public:
    void add(std::unique_ptr<IFilter> filter);
    cv::Mat process(const cv::Mat& input) const;
    std::size_t size() const { return filters_.size(); }

private:
    std::vector<std::unique_ptr<IFilter>> filters_;
};

}  // namespace photonflow
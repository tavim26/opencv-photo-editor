#include "photonflow/Pipeline.hpp"

namespace photonflow {

void Pipeline::add(std::unique_ptr<IFilter> filter) {
    filters_.push_back(std::move(filter));
}

cv::Mat Pipeline::process(const cv::Mat& input) const {
    cv::Mat current = input.clone();  
    
    for (const auto& f : filters_) 
    {
        if (f->enabled()) 
        {
            current = f->apply(current);
        }
    }
    return current;
}

}  // namespace photonflow
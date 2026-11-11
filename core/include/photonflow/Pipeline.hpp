#pragma once
#include "photonflow/IFilter.hpp"

#include <cstddef>
#include <memory>
#include <vector>

namespace photonflow {

// Unique identifier of a filter inside a pipeline.
using FilterId = int;
constexpr FilterId kInvalidFilterId = 0;

class Pipeline {
public:
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    // Modifying the list 

    FilterId add(std::unique_ptr<IFilter> filter);

    FilterId insert(std::size_t index, std::unique_ptr<IFilter> filter);

    void insertWithId(std::size_t index, std::unique_ptr<IFilter> filter, FilterId id);

    std::unique_ptr<IFilter> remove(FilterId id);

    bool moveTo(FilterId id, std::size_t newIndex);

    void clear();

    // Reading the lis

    IFilter* get(FilterId id);
    const IFilter* get(FilterId id) const;

    FilterId idAt(std::size_t index) const;

    std::size_t indexOf(FilterId id) const;

    std::size_t size() const { return entries_.size(); }
    bool empty() const { return entries_.empty(); }

    //  Processing 

    cv::Mat process(const cv::Mat& input) const;

private:
    // A filter together with its id.
    struct Entry {
        FilterId id;
        std::unique_ptr<IFilter> filter;
    };

    std::vector<Entry> entries_;
    FilterId nextId_ = 1;  
};

}  // namespace photonflow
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
    // Returned by indexOf() when the id is not found.
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    // ---- Modifying the list ----

    // Adds a filter at the end and returns its new id.
    FilterId add(std::unique_ptr<IFilter> filter);

    // Adds a filter at the given position and returns its new id.
    FilterId insert(std::size_t index, std::unique_ptr<IFilter> filter);

    // Same as insert, but with an id chosen by the caller (used for undo/redo).
    void insertWithId(std::size_t index, std::unique_ptr<IFilter> filter, FilterId id);

    // Removes a filter and gives it back. Returns nullptr if the id is unknown.
    std::unique_ptr<IFilter> remove(FilterId id);

    // Moves a filter to a new position. Returns false if the id or position is invalid.
    bool moveTo(FilterId id, std::size_t newIndex);

    void clear();

    // ---- Reading the list ----

    // Returns nullptr if the id is unknown. The pipeline keeps ownership.
    IFilter* get(FilterId id);
    const IFilter* get(FilterId id) const;

    // Returns kInvalidFilterId if the index is out of range.
    FilterId idAt(std::size_t index) const;

    // Returns npos if the id is unknown.
    std::size_t indexOf(FilterId id) const;

    std::size_t size() const { return entries_.size(); }
    bool empty() const { return entries_.empty(); }

    // ---- Processing ----

    // Runs all enabled filters in order. The input image is not modified.
    cv::Mat process(const cv::Mat& input) const;

private:
    // A filter together with its id.
    struct Entry {
        FilterId id;
        std::unique_ptr<IFilter> filter;
    };

    std::vector<Entry> entries_;
    FilterId nextId_ = 1;  // 0 is reserved for kInvalidFilterId
};

}  // namespace photonflow
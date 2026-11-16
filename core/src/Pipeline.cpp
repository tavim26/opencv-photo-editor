#include "photonflow/Pipeline.hpp"

#include <stdexcept>
#include <utility>

namespace photonflow {

FilterId Pipeline::add(std::unique_ptr<IFilter> filter) {

    return insert(entries_.size(), std::move(filter));
}

FilterId Pipeline::insert(std::size_t index, std::unique_ptr<IFilter> filter) {

    const FilterId newId = nextId_;
    insertWithId(index, std::move(filter), newId);
    return newId;
}

void Pipeline::insertWithId(std::size_t index, std::unique_ptr<IFilter> filter, FilterId id) {
    
    if (filter == nullptr) 
    {
        throw std::invalid_argument("Pipeline: filter must not be null");
    }
    if (index > entries_.size()) 
    {
        throw std::out_of_range("Pipeline: insert position is out of range");
    }
    if (id == kInvalidFilterId || indexOf(id) != npos) 
    {
        throw std::invalid_argument("Pipeline: filter id is invalid or already used");
    }

    Entry entry{id, std::move(filter)};
    entries_.insert(entries_.begin() + index, std::move(entry));

    if (id >= nextId_) 
    {
        nextId_ = id + 1;
    }
}

std::unique_ptr<IFilter> Pipeline::remove(FilterId id) 
{
    const std::size_t index = indexOf(id);
    if (index == npos) 
    {
        return nullptr;
    }

    // Take the filter out of the entry first, then erase the empty entry.
    std::unique_ptr<IFilter> removed = std::move(entries_[index].filter);
    entries_.erase(entries_.begin() + index);
    return removed;
}

bool Pipeline::moveTo(FilterId id, std::size_t newIndex) 
{
    const std::size_t currentIndex = indexOf(id);
    if (currentIndex == npos || newIndex >= entries_.size()) 
    {
        return false;
    }
    if (currentIndex == newIndex) 
    {
        return true;  
    }

    // Take the entry out of the list, then insert it at the new position.
    Entry entry = std::move(entries_[currentIndex]);
    entries_.erase(entries_.begin() + currentIndex);
    entries_.insert(entries_.begin() + newIndex, std::move(entry));
    return true;
}

void Pipeline::clear() {
    entries_.clear();
}

IFilter* Pipeline::get(FilterId id) {

    const std::size_t index = indexOf(id);

    if (index == npos) 
    {
        return nullptr;
    }
    return entries_[index].filter.get();
}

const IFilter* Pipeline::get(FilterId id) const {

    const std::size_t index = indexOf(id);

    if (index == npos) 
    {
        return nullptr;
    }
    return entries_[index].filter.get();
}

FilterId Pipeline::idAt(std::size_t index) const {

    if (index >= entries_.size()) 
    {
        return kInvalidFilterId;
    }
    return entries_[index].id;
}

std::size_t Pipeline::indexOf(FilterId id) const {

    for (std::size_t index = 0; index < entries_.size(); ++index) 
    {
        if (entries_[index].id == id) 
        {
            return index;
        }
    }
    return npos;
}


    cv::Mat Pipeline::process(const cv::Mat& input) const {

    // Shallow copy: both variables point to the same pixels for now.
    cv::Mat current = input;

    for (const Entry& entry : entries_)
    {
        if (entry.filter->enabled())
        {
            // apply() returns a new image, so the input is never modified.
            current = entry.filter->apply(current);
        }
    }
    return current;
}

Pipeline Pipeline::clone() const {

    Pipeline copy;

    for (const Entry& entry : entries_)
    {
        copy.insertWithId(copy.size(), entry.filter->clone(), entry.id);
    }

    copy.nextId_ = nextId_;
    return copy;
}

}  // namespace photonflow
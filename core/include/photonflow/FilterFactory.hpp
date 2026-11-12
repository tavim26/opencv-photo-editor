#pragma once
#include "photonflow/IFilter.hpp"

#include <memory>
#include <string>
#include <vector>

namespace photonflow {

    // Creates filters from their type id, with default parameters.
    class FilterFactory {
    public:
        static std::unique_ptr<IFilter> create(const std::string& typeId);

        // All type ids that create() understands (the GUI uses this for its menu).
        static std::vector<std::string> availableTypeIds();
    };

}  // namespace photonflow
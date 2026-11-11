#include "photonflow/IFilter.hpp"

#include <stdexcept>

namespace photonflow {

void IFilter::addParameter(const FilterParameter& parameter) {
    parameters_.push_back(parameter);
}

bool IFilter::setParameter(const std::string& key, double value) {

    for (FilterParameter& parameter : parameters_) 
    {
        if (parameter.key == key) 
        {
            parameter.setValue(value);  // clamps to the allowed range
            return true;
        }
    }
    return false;  // unknown key
}

double IFilter::parameterValue(const std::string& key) const {

    for (const FilterParameter& parameter : parameters_) 
    {
        if (parameter.key == key) 
        {
            return parameter.value;
        }
    }

    
    throw std::out_of_range("Unknown filter parameter: " + key);
}

}  // namespace photonflow
#pragma once
#include <algorithm>
#include <string>

namespace photonflow {

// Describes one adjustable value of a filter.
// The GUI reads this description to build a slider without knowing which filter it belongs to.
struct FilterParameter {
    std::string key;      
    std::string label;    
    double value;        
    double minValue;      
    double maxValue;      
    double defaultValue;  

    FilterParameter(const std::string& keyArg,
                    const std::string& labelArg,
                    double initialValue,
                    double minArg,
                    double maxArg,
                    double defaultArg)
        : key(keyArg),
          label(labelArg),
          value(0.0),
          minValue(minArg),
          maxValue(maxArg),
          defaultValue(defaultArg) {
        // The range is already stored, so the initial value can be clamped.
        setValue(initialValue);
    }

    // Stores a new value, forcing it to stay inside [minValue, maxValue].
    void setValue(double newValue) {
        value = std::clamp(newValue, minValue, maxValue);
    }

    void reset() { value = defaultValue; }
};

}  // namespace photonflow
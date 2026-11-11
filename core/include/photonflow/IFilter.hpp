#pragma once
#include "photonflow/FilterParameter.hpp"

#include <opencv2/core.hpp>
#include <string>
#include <vector>

namespace photonflow {

class IFilter {
public:
    virtual ~IFilter() = default;  

    // Every concrete filter must implement these two functions.
    virtual cv::Mat apply(const cv::Mat& input) const = 0;
    virtual std::string name() const = 0;

    bool enabled() const { return enabled_; }
    void setEnabled(bool enabled) { enabled_ = enabled; }

    // Read-only list of the adjustable parameters (empty for some filters).
    const std::vector<FilterParameter>& parameters() const { return parameters_; }

    // Changes a parameter by key. The value is clamped to the allowed range.
    // Returns false if this filter has no parameter with that key.
    bool setParameter(const std::string& key, double value);

    // Returns the current value of a parameter.
    // Throws std::out_of_range if the key does not exist.
    double parameterValue(const std::string& key) const;

protected:
    // Called by derived classes (in their constructors) to declare a parameter.
    void addParameter(const FilterParameter& parameter);

private:
    bool enabled_ = true;
    std::vector<FilterParameter> parameters_;
};

}  // namespace photonflow
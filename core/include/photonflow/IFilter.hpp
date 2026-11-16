#pragma once
#include "photonflow/FilterParameter.hpp"

#include <opencv2/core.hpp>
#include <string>
#include <vector>
#include <memory>

namespace photonflow {

class IFilter {
public:
    virtual ~IFilter() = default;  

    virtual cv::Mat apply(const cv::Mat& input) const = 0;
    virtual std::string name() const = 0;

    virtual std::string typeId() const = 0;

    // Makes an independent copy of this filter.
    virtual std::unique_ptr<IFilter> clone() const = 0;

    bool enabled() const { return enabled_; }
    void setEnabled(bool enabled) { enabled_ = enabled; }

    const std::vector<FilterParameter>& parameters() const { return parameters_; }

    bool setParameter(const std::string& key, double value);

    double parameterValue(const std::string& key) const;

protected:
    void addParameter(const FilterParameter& parameter);

private:
    bool enabled_ = true;
    std::vector<FilterParameter> parameters_;
};

}  // namespace photonflow
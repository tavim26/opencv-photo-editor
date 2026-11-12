#include "photonflow/FilterFactory.hpp"

#include "photonflow/BlurFilter.hpp"
#include "photonflow/BoxBlurFilter.hpp"
#include "photonflow/BrightnessFilter.hpp"
#include "photonflow/CannyFilter.hpp"
#include "photonflow/GrayscaleFilter.hpp"
#include "photonflow/InvertFilter.hpp"

namespace photonflow {

    std::unique_ptr<IFilter> FilterFactory::create(const std::string& typeId) {

        if (typeId == "grayscale")
        {
            return std::make_unique<GrayscaleFilter>();
        }
        if (typeId == "brightness")
        {
            return std::make_unique<BrightnessFilter>();
        }
        if (typeId == "blur")
        {
            return std::make_unique<BlurFilter>();
        }
        if (typeId == "box_blur")
        {
            return std::make_unique<BoxBlurFilter>();
        }
        if (typeId == "canny")
        {
            return std::make_unique<CannyFilter>();
        }
        if (typeId == "invert")
        {
            return std::make_unique<InvertFilter>();
        }

        return nullptr;  // unknown type
    }

    std::vector<std::string> FilterFactory::availableTypeIds() {

        // Keep this list in sync with create() above.
        return {"grayscale", "brightness", "blur", "box_blur", "canny", "invert"};
    }

}  // namespace photonflow
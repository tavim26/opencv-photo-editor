#include "photonflow/BlurFilter.hpp"
#include "photonflow/BrightnessFilter.hpp"
#include "photonflow/CannyFilter.hpp"
#include "photonflow/GrayscaleFilter.hpp"
#include "photonflow/Pipeline.hpp"

#include <opencv2/imgcodecs.hpp>

#include <iostream>
#include <memory>

#include "photonflow/BoxBlurFilter.hpp"
#include "photonflow/FilterFactory.hpp"
#include "photonflow/InvertFilter.hpp"

namespace {

// Prints every filter and its parameters, the same way a GUI would read them.
void printPipeline(const photonflow::Pipeline& pipeline) {

    for (std::size_t position = 0; position < pipeline.size(); ++position) 
    {
        const photonflow::FilterId id = pipeline.idAt(position);
        const photonflow::IFilter* filter = pipeline.get(id);

        std::cout << "[" << position << "] id=" << id << "  " << filter->name();

        if (!filter->enabled()) 
        {
            std::cout << "  (disabled)";
        }
        std::cout << "\n";

        for (const photonflow::FilterParameter& parameter : filter->parameters()) 
        {
            std::cout << "      " << parameter.label << " = " << parameter.value
                      << "  (range " << parameter.minValue << " .. "
                      << parameter.maxValue << ")\n";
        }
    }
}

}  // namespace


int main(int argc, char** argv) {

    if (argc < 3) 
    {
        std::cerr << "Usage: " << argv[0] << " <input> <output>\n";
        return 1;
    }

    cv::Mat image = cv::imread(argv[1], cv::IMREAD_COLOR);

    if (image.empty()) 
    {
        std::cerr << "Could not read image: " << argv[1] << "\n";
        return 1;
    }

    photonflow::Pipeline pipeline;
    pipeline.add(std::make_unique<photonflow::GrayscaleFilter>());
    pipeline.add(std::make_unique<photonflow::BrightnessFilter>(20.0, 1.2));

    const photonflow::FilterId blurId = pipeline.add(std::make_unique<photonflow::BoxBlurFilter>(1.0));
    pipeline.add(std::make_unique<photonflow::CannyFilter>(60.0, 160.0));
    pipeline.add(std::make_unique<photonflow::InvertFilter>());

    // Create a filter from text, the way the GUI menu will do it.
    std::unique_ptr<photonflow::IFilter> extra = photonflow::FilterFactory::create("box_blur");
    if (extra != nullptr)
    {
        pipeline.add(std::move(extra));
    }

    // Change a parameter after the filter was added, using only its id and key.
    photonflow::IFilter* blur = pipeline.get(blurId);
    if (blur != nullptr)
    {
        blur->setParameter("radius", 3.0);
    }

    printPipeline(pipeline);

    cv::Mat result = pipeline.process(image);

    if (!cv::imwrite(argv[2], result)) 
    {
        std::cerr << "Could not write: " << argv[2] << "\n";
        return 1;
    }
    std::cout << "Saved " << argv[2] << " (" << pipeline.size() << " filters)\n";
    return 0;
}
#include "photonflow/BlurFilter.hpp"
#include "photonflow/BrightnessFilter.hpp"
#include "photonflow/CannyFilter.hpp"
#include "photonflow/Pipeline.hpp"
#include <photonflow/GrayscaleFilter.hpp>

#include <opencv2/imgcodecs.hpp>
#include <iostream>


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
    pipeline.add(std::make_unique<photonflow::BlurFilter>(1.5));
    pipeline.add(std::make_unique<photonflow::CannyFilter>(60.0, 160.0));

    cv::Mat result = pipeline.process(image);

    if (!cv::imwrite(argv[2], result)) 
    {
        std::cerr << "Could not write: " << argv[2] << "\n";
        return 1;
    }
    std::cout << "Saved " << argv[2] << " (" << pipeline.size() << " filters)\n";
    return 0;
}
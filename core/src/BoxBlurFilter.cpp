#include "photonflow/BoxBlurFilter.hpp"

#include <algorithm>
#include <cmath>

namespace photonflow {

    namespace {

        constexpr const char* kRadiusKey = "radius";

    }  // namespace

    BoxBlurFilter::BoxBlurFilter(double radius) {
        addParameter(FilterParameter(kRadiusKey, "Radius (pixels)",
                                     radius, 0.0, 10.0, 2.0));
    }

    cv::Mat BoxBlurFilter::apply(const cv::Mat& input) const {

        const int radius = static_cast<int>(std::lround(parameterValue(kRadiusKey)));

        if (radius <= 0)
        {
            return input.clone();
        }

        cv::Mat output(input.rows, input.cols, input.type());
        const int channels = input.channels();

        const int side = 2 * radius + 1;
        const int pixelCount = side * side;  // how many pixels go into each average

        for (int y = 0; y < input.rows; ++y)
        {
            uchar* outputRow = output.ptr<uchar>(y);

            for (int x = 0; x < input.cols; ++x)
            {
                for (int c = 0; c < channels; ++c)
                {
                    int sum = 0;

                    // Add up the square of neighbours around (x, y).
                    for (int dy = -radius; dy <= radius; ++dy)
                    {
                        // Stay inside the image: use the nearest valid row/column.
                        const int neighbourY = std::clamp(y + dy, 0, input.rows - 1);
                        const uchar* neighbourRow = input.ptr<uchar>(neighbourY);

                        for (int dx = -radius; dx <= radius; ++dx)
                        {
                            const int neighbourX = std::clamp(x + dx, 0, input.cols - 1);
                            sum += neighbourRow[neighbourX * channels + c];
                        }
                    }

                    // Adding half of pixelCount makes the division round, not cut.
                    outputRow[x * channels + c] = static_cast<uchar>((sum + pixelCount / 2) / pixelCount);
                }
            }
        }
        return output;
    }

}  // namespace photonflow
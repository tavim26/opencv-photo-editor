#include "photonflow/InvertFilter.hpp"

#include <opencv2/core/mat.hpp>

namespace photonflow {

    cv::Mat InvertFilter::apply(const cv::Mat& input) const {

        cv::Mat output(input.rows, input.cols, input.type());
        const int channels = input.channels();

        // With 4 channels (B, G, R, A) the alpha channel must stay unchanged.
        const int colorChannels = (channels == 4) ? 3 : channels;

        for (int y = 0; y < input.rows; ++y)
        {
            const uchar* sourceRow = input.ptr<uchar>(y);
            uchar* outputRow = output.ptr<uchar>(y);

            for (int x = 0; x < input.cols; ++x)
            {
                for (int c = 0; c < channels; ++c)
                {
                    const int index = x * channels + c;

                    if (c < colorChannels)
                    {
                        outputRow[index] = static_cast<uchar>(255 - sourceRow[index]);
                    }
                    else
                    {
                        outputRow[index] = sourceRow[index];  // alpha
                    }
                }
            }
        }
        return output;
    }

}  // namespace photonflow
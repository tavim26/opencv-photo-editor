#include "photonflow/GrayscaleFilter.hpp"

namespace photonflow {

    cv::Mat GrayscaleFilter::apply(const cv::Mat& input) const {

        if (input.channels() == 1)
        {
            return input.clone();
        }

        // Output always has 3 channels (B, G, R) so the next filter gets the same layout.
        cv::Mat output(input.rows, input.cols, CV_8UC3);
        const int channels = input.channels();  

        for (int y = 0; y < input.rows; ++y)
        {
            const uchar* sourceRow = input.ptr<uchar>(y);
            uchar* outputRow = output.ptr<uchar>(y);

            for (int x = 0; x < input.cols; ++x)
            {
                const int blue = sourceRow[x * channels + 0];
                const int green = sourceRow[x * channels + 1];
                const int red = sourceRow[x * channels + 2];

                // The eye sees green brighter than red, and red brighter than blue.
                const double gray = 0.114 * blue + 0.587 * green + 0.299 * red;
                const uchar value = cv::saturate_cast<uchar>(gray);

                outputRow[x * 3 + 0] = value;
                outputRow[x * 3 + 1] = value;
                outputRow[x * 3 + 2] = value;
            }
        }
        return output;
    }

}  // namespace photonflow
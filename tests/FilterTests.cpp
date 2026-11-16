#include "photonflow/BoxBlurFilter.hpp"
#include "photonflow/BrightnessFilter.hpp"
#include "photonflow/FilterFactory.hpp"
#include "photonflow/InvertFilter.hpp"

#include <gtest/gtest.h>
#include <opencv2/core.hpp>

namespace {

// A small image with different values in every pixel and channel.
cv::Mat makeTestImage() {

    cv::Mat image(4, 4, CV_8UC3);

    for (int y = 0; y < image.rows; ++y)
    {
        for (int x = 0; x < image.cols; ++x)
        {
            image.at<cv::Vec3b>(y, x) = cv::Vec3b(
                static_cast<uchar>(x * 60),
                static_cast<uchar>(y * 60),
                static_cast<uchar>((x + y) * 30));
        }
    }
    return image;
}

// True if both images have exactly the same pixels.
bool sameImage(const cv::Mat& a, const cv::Mat& b) {

    return a.size() == b.size() && a.type() == b.type() && cv::norm(a, b, cv::NORM_INF) == 0.0;
}

}  // namespace

TEST(FilterTest, InvertTwiceGivesOriginal) {

    const cv::Mat image = makeTestImage();
    photonflow::InvertFilter invert;

    const cv::Mat result = invert.apply(invert.apply(image));

    EXPECT_TRUE(sameImage(result, image));
}

TEST(FilterTest, BrightnessMatchesOpenCV) {

    const cv::Mat image = makeTestImage();
    photonflow::BrightnessFilter brightness(20.0, 1.2);  // offset, contrast

    // Reference result made by OpenCV: pixel * contrast + offset.
    cv::Mat expected;
    image.convertTo(expected, -1, 1.2, 20.0);

    EXPECT_TRUE(sameImage(brightness.apply(image), expected));
}

TEST(FilterTest, ParameterIsClampedToItsRange) {

    photonflow::BoxBlurFilter blur;  // radius range is [0, 10]
    blur.setParameter("radius", 100.0);

    double radius = -1.0;
    for (const photonflow::FilterParameter& parameter : blur.parameters())
    {
        if (parameter.key == "radius")
        {
            radius = parameter.value;
        }
    }

    EXPECT_DOUBLE_EQ(radius, 10.0);
}

TEST(FactoryTest, CreatesEveryAvailableFilter) {

    for (const std::string& typeId : photonflow::FilterFactory::availableTypeIds())
    {
        std::unique_ptr<photonflow::IFilter> filter = photonflow::FilterFactory::create(typeId);

        ASSERT_NE(filter, nullptr) << "Cannot create: " << typeId;
        EXPECT_EQ(filter->typeId(), typeId);
    }
}
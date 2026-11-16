#include "photonflow/BoxBlurFilter.hpp"
#include "photonflow/GrayscaleFilter.hpp"
#include "photonflow/InvertFilter.hpp"
#include "photonflow/Pipeline.hpp"

#include <gtest/gtest.h>

#include <memory>
#include <string>

namespace {

    // Returns the current value of a parameter, or -1 if the key does not exist.
    double valueOf(const photonflow::IFilter& filter, const std::string& key) {

        for (const photonflow::FilterParameter& parameter : filter.parameters())
        {
            if (parameter.key == key)
            {
                return parameter.value;
            }
        }
        return -1.0;
    }

}  // namespace

TEST(PipelineTest, AddAndRemoveChangesSize) {

    photonflow::Pipeline pipeline;
    EXPECT_TRUE(pipeline.empty());

    const photonflow::FilterId id = pipeline.add(std::make_unique<photonflow::InvertFilter>());
    EXPECT_EQ(pipeline.size(), 1u);

    std::unique_ptr<photonflow::IFilter> removed = pipeline.remove(id);
    EXPECT_NE(removed, nullptr);
    EXPECT_TRUE(pipeline.empty());
}

TEST(PipelineTest, MoveToChangesOrder) {

    photonflow::Pipeline pipeline;
    const photonflow::FilterId first = pipeline.add(std::make_unique<photonflow::InvertFilter>());
    const photonflow::FilterId second = pipeline.add(std::make_unique<photonflow::GrayscaleFilter>());

    EXPECT_TRUE(pipeline.moveTo(first, 1));

    EXPECT_EQ(pipeline.idAt(0), second);
    EXPECT_EQ(pipeline.idAt(1), first);
}

TEST(PipelineTest, CloneIsIndependentFromOriginal) {

    photonflow::Pipeline pipeline;
    const photonflow::FilterId id = pipeline.add(std::make_unique<photonflow::BoxBlurFilter>(2.0));

    photonflow::Pipeline copy = pipeline.clone();

    // Change the original only.
    pipeline.get(id)->setParameter("radius", 5.0);

    EXPECT_EQ(copy.size(), 1u);
    EXPECT_DOUBLE_EQ(valueOf(*copy.get(id), "radius"), 2.0);
    EXPECT_DOUBLE_EQ(valueOf(*pipeline.get(id), "radius"), 5.0);
}
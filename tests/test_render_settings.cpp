//
// Created by Daniel on 27/12/2026.
//

#include <gtest/gtest.h>
#include <stdexcept>

#include "rt/render_settings.hpp"

TEST(RenderSettingsTest, DefaultSettings) {
    const rt::RenderSettings settings{};

    EXPECT_EQ(settings.samplesPerAxis, 1u);
    EXPECT_EQ(settings.maxDepth, 5);
    EXPECT_NO_THROW(settings.validate());
}

TEST(RenderSettingsTest, ValidCustomSettings) {
    const rt::RenderSettings settings{
        .samplesPerAxis = 4,
        .maxDepth = 10
    };

    EXPECT_NO_THROW(settings.validate());
}

TEST(RenderSettingsTest, ZeroSamples) {
    const rt::RenderSettings settings{
        .samplesPerAxis = 0
    };

    EXPECT_THROW(settings.validate(), std::invalid_argument);
}

TEST(RenderSettingsTest, ZeroDepth) {
    const rt::RenderSettings settings{
        .maxDepth = 0
    };

    EXPECT_THROW(settings.validate(), std::invalid_argument);
}

TEST(RenderSettingsTest, NegativeDepth) {
    const rt::RenderSettings settings{
        .maxDepth = -1
    };

    EXPECT_THROW(settings.validate(), std::invalid_argument);
}
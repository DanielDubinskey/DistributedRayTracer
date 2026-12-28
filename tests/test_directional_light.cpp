//
// Created by Daniel on 27/12/2026.
//

#include <gtest/gtest.h>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <initializer_list>

#include "rt/directional_light.hpp"

TEST(DirectionalLightTest, DefaultIntensity) {
    const rt::DirectionalLight light{{0, 1, 0}};

    EXPECT_DOUBLE_EQ(light.getIntensity(), 1.0);
}

TEST(DirectionalLightTest, DirectionNormalization) {
    const rt::DirectionalLight light{{-3, -4, 0}};
    const auto direction = light.getDirection();

    EXPECT_NEAR(direction.x, -0.6, 1e-9);
    EXPECT_NEAR(direction.y, -0.8, 1e-9);
    EXPECT_NEAR(direction.z, 0.0, 1e-9);
    EXPECT_NEAR(direction.length(), 1.0, 1e-9);
}

TEST(DirectionalLightTest, CustomIntensity) {
    const rt::DirectionalLight light{{0, 1, 0}, 2.5};

    EXPECT_DOUBLE_EQ(light.getIntensity(), 2.5);
}

TEST(DirectionalLightTest, ZeroIntensity) {
    const rt::DirectionalLight light{{0, 1, 0}, 0.0};

    EXPECT_DOUBLE_EQ(light.getIntensity(), 0.0);
}

TEST(DirectionalLightTest, NegativeIntensity) {
    EXPECT_THROW(
        rt::DirectionalLight({0, 1, 0}, -1.0),
        std::invalid_argument
    );
}

TEST(DirectionalLightTest, NonFiniteIntensity) {
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();

    for (double value : {inf, -inf, nan}) {
        EXPECT_THROW(
            rt::DirectionalLight({0, 1, 0}, value),
            std::invalid_argument
        );
    }
}

TEST(DirectionalLightTest, ZeroDirection) {
    EXPECT_THROW(
        rt::DirectionalLight({0, 0, 0}),
        std::invalid_argument
    );
}

TEST(DirectionalLightTest, NonFiniteDirection) {
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();

    for (double value : {inf, -inf, nan}) {
        EXPECT_THROW(
            rt::DirectionalLight({value, 1, 1}),
            std::invalid_argument
        );

        EXPECT_THROW(
            rt::DirectionalLight({1, value, 1}),
            std::invalid_argument
        );

        EXPECT_THROW(
            rt::DirectionalLight({1, 1, value}),
            std::invalid_argument
        );
    }
}

TEST(DirectionalLightTest, ExtremeDirectionMagnitudes) {
    const double large = std::numeric_limits<double>::max();
    const double small = std::numeric_limits<double>::min();

    for (double value : {large, small}) {
        const rt::DirectionalLight light{{value, -value, 0}};
        const auto direction = light.getDirection();

        EXPECT_NEAR(direction.x, 1.0 / std::sqrt(2.0), 1e-9);
        EXPECT_NEAR(direction.y, -1.0 / std::sqrt(2.0), 1e-9);
        EXPECT_NEAR(direction.z, 0.0, 1e-9);
        EXPECT_NEAR(direction.length(), 1.0, 1e-9);
    }
}
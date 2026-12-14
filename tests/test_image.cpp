//
// Created by Daniel on 14/12/2026.
//

#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>
#include "rt/image.hpp"

namespace {

    void expectColor(const rt::Color& color,
                     double r, double g, double b) {
        EXPECT_DOUBLE_EQ(color.x, r);
        EXPECT_DOUBLE_EQ(color.y, g);
        EXPECT_DOUBLE_EQ(color.z, b);
    }

}

TEST(ImageTest, Dimensions) {
    const rt::Image image{640, 360};

    EXPECT_EQ(image.getWidth(), 640u);
    EXPECT_EQ(image.getHeight(), 360u);
}

TEST(ImageTest, DefaultPixelInitialization) {
    const rt::Image image{4, 3};

    for (std::size_t y = 0; y < image.getHeight(); ++y) {
        for (std::size_t x = 0; x < image.getWidth(); ++x) {
            expectColor(image.getPixel(x, y), 0.0, 0.0, 0.0);
        }
    }
}

TEST(ImageTest, SetAndGetPixel) {
    rt::Image image{4, 3};

    image.setPixel(2, 1, rt::Color{0.2, 0.5, 0.8});

    expectColor(image.getPixel(2, 1), 0.2, 0.5, 0.8);
}

TEST(ImageTest, PixelIndependence) {
    rt::Image image{4, 3};

    image.setPixel(0, 0, rt::Color{1.0, 0.0, 0.0});
    image.setPixel(3, 2, rt::Color{0.0, 1.0, 0.0});
    image.setPixel(1, 1, rt::Color{0.0, 0.0, 1.0});

    expectColor(image.getPixel(0, 0), 1.0, 0.0, 0.0);
    expectColor(image.getPixel(3, 2), 0.0, 1.0, 0.0);
    expectColor(image.getPixel(1, 1), 0.0, 0.0, 1.0);
    expectColor(image.getPixel(2, 1), 0.0, 0.0, 0.0);
}

TEST(ImageTest, OverwritePixel) {
    rt::Image image{3, 3};

    image.setPixel(1, 1, rt::Color{1.0, 0.0, 0.0});
    image.setPixel(1, 1, rt::Color{0.0, 1.0, 0.0});

    expectColor(image.getPixel(1, 1), 0.0, 1.0, 0.0);
}

TEST(ImageTest, SinglePixelImage) {
    rt::Image image{1, 1};

    EXPECT_EQ(image.getWidth(), 1u);
    EXPECT_EQ(image.getHeight(), 1u);

    image.setPixel(0, 0, rt::Color{0.3, 0.6, 0.9});

    expectColor(image.getPixel(0, 0), 0.3, 0.6, 0.9);
}

TEST(ImageTest, InvalidDimensions) {
    EXPECT_THROW(rt::Image(0, 10), std::invalid_argument);
    EXPECT_THROW(rt::Image(10, 0), std::invalid_argument);
    EXPECT_THROW(rt::Image(0, 0), std::invalid_argument);
}

TEST(ImageTest, DimensionOverflow) {
    const std::size_t max =
        std::numeric_limits<std::size_t>::max();

    EXPECT_THROW(rt::Image(max, 2), std::overflow_error);
    EXPECT_THROW(rt::Image(2, max), std::overflow_error);
}

TEST(ImageTest, GetPixelOutOfBounds) {
    const rt::Image image{4, 3};

    EXPECT_THROW(
        static_cast<void>(image.getPixel(4, 0)),
        std::out_of_range
    );

    EXPECT_THROW(
        static_cast<void>(image.getPixel(0, 3)),
        std::out_of_range
    );

    EXPECT_THROW(
        static_cast<void>(image.getPixel(4, 3)),
        std::out_of_range
    );
}

TEST(ImageTest, SetPixelOutOfBounds) {
    rt::Image image{4, 3};
    const rt::Color color{1.0, 0.0, 0.0};

    EXPECT_THROW(image.setPixel(4, 0, color), std::out_of_range);
    EXPECT_THROW(image.setPixel(0, 3, color), std::out_of_range);
    EXPECT_THROW(image.setPixel(4, 3, color), std::out_of_range);
}
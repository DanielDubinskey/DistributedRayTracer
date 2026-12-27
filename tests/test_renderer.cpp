//
// Created by Daniel on 14/12/2026.
//

#include <gtest/gtest.h>
#include <cmath>
#include <memory>
#include <stdexcept>

#include "rt/renderer.hpp"
#include "rt/hittable_list.hpp"
#include "rt/sphere.hpp"

namespace {

    void expectColor(const rt::Color& color,
                     double r, double g, double b) {
        EXPECT_NEAR(color.x, r, 1e-9);
        EXPECT_NEAR(color.y, g, 1e-9);
        EXPECT_NEAR(color.z, b, 1e-9);
    }

    void expectColor(const rt::Color& actual,
                     const rt::Color& expected) {
        expectColor(actual, expected.x, expected.y, expected.z);
    }

}

TEST(RendererTest, BackgroundColor) {
    const rt::HittableList world;

    const rt::Ray up{{0, 0, 0}, {0, 1, 0}};
    const rt::Ray down{{0, 0, 0}, {0, -1, 0}};
    const rt::Ray horizontal{{0, 0, 0}, {0, 0, -1}};

    expectColor(rt::rayColor(up, world), 0.5, 0.7, 1.0);
    expectColor(rt::rayColor(down, world), 1.0, 1.0, 1.0);
    expectColor(rt::rayColor(horizontal, world), 0.75, 0.85, 1.0);
}

TEST(RendererTest, RecursionDepthLimit) {
    const rt::HittableList world;
    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    expectColor(rt::rayColor(ray, world, 0), 0, 0, 0);
    expectColor(rt::rayColor(ray, world, -1), 0, 0, 0);
    expectColor(rt::rayColor(ray, world, 1), 0.75, 0.85, 1.0);
}

TEST(RendererTest, OpaqueMaterial) {
    rt::HittableList world;

    const rt::Material material{
            {0.8, 0.4, 0.2},
            0.0
        };

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{0, 0, -5}, 1.0, material));

    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    const double intensity = 0.15 + 0.85 / std::sqrt(3.0);

    expectColor(
        rt::rayColor(ray, world),
        intensity * 0.8,
        intensity * 0.4,
        intensity * 0.2
    );
}

TEST(RendererTest, Shadow) {
    rt::HittableList world;

    const rt::Material material{
            {0.8, 0.4, 0.2},
            0.5
        };

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{0, 0, -5}, 1.0, material));

    // Blocks the light without blocking the camera ray.
    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{-1, 1, -3}, 0.25));

    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    expectColor(
        rt::rayColor(ray, world),
        0.15 * 0.8,
        0.15 * 0.4,
        0.15 * 0.2
    );
}

TEST(RendererTest, SpecularLighting) {
    rt::HittableList world;

    const rt::Material material{
            {0.0, 0.0, 0.0},
            0.6,
            2.0
        };

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{0, 0, -5}, 1.0, material));

    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    expectColor(rt::rayColor(ray, world), 0.2, 0.2, 0.2);
}

TEST(RendererTest, PerfectReflection) {
    rt::HittableList world;

    const rt::Material mirror{
            {0.8, 0.2, 0.2},
            0.0,
            32.0,
            1.0
        };

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{0, 0, -5}, 1.0, mirror));

    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    expectColor(rt::rayColor(ray, world, 5), 0.75, 0.85, 1.0);
    expectColor(rt::rayColor(ray, world, 1), 0.0, 0.0, 0.0);
}

TEST(RendererTest, PerfectTransparency) {
    rt::HittableList world;

    const rt::Material glass{
            {0.8, 0.2, 0.2},
            0.0,
            32.0,
            0.0,
            1.0,
            1.5
        };

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{0, 0, -5}, 1.0, glass));

    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    expectColor(rt::rayColor(ray, world, 5), 0.75, 0.85, 1.0);
    expectColor(rt::rayColor(ray, world, 3), 0.75, 0.85, 1.0);
    expectColor(rt::rayColor(ray, world, 2), 0.0, 0.0, 0.0);
}

TEST(RendererTest, MixedMaterial) {
    rt::HittableList world;

    const rt::Material material{
            {0.8, 0.4, 0.2},
            0.0,
            32.0,
            0.5,
            0.0
        };

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{0, 0, -5}, 1.0, material));

    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    const double intensity = 0.15 + 0.85 / std::sqrt(3.0);

    const rt::Color localColor = intensity * material.getAlbedo();
    const rt::Color reflectedColor{0.75, 0.85, 1.0};

    const rt::Color expected =
        0.5 * localColor + 0.5 * reflectedColor;

    expectColor(rt::rayColor(ray, world, 5), expected);
}

TEST(RendererTest, InvalidSampleCount) {
    rt::Image image{4, 4};
    const rt::Camera camera{4, 4};
    const rt::HittableList world;

    EXPECT_THROW(
        rt::render(image, camera, world,{0, 5}),
        std::invalid_argument
    );
}

TEST(RendererTest, SingleSampleRendering) {
    rt::Image image{4, 3};
    const rt::Camera camera{4, 3};
    const rt::HittableList world;

    rt::render(image, camera, world,{1, 5});

    for (std::size_t y = 0; y < image.getHeight(); ++y) {
        for (std::size_t x = 0; x < image.getWidth(); ++x) {

            const rt::Color expected =
                rt::rayColor(camera.getRay(x, y), world, 5);

            expectColor(image.getPixel(x, y), expected);
        }
    }
}

TEST(RendererTest, AntiAliasing) {
    rt::Image image{1, 1};
    const rt::Camera camera{1, 1};

    rt::HittableList world;

    const rt::Material material{
        {0.8, 0.2, 0.2},
        0.0
    };

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{-0.5, 0.5, -1.0}, 0.2, material));

    const rt::Color c1 = rt::rayColor(
        camera.getRay(0, 0, 0.25, 0.25), world, 5);

    const rt::Color c2 = rt::rayColor(
        camera.getRay(0, 0, 0.75, 0.25), world, 5);

    const rt::Color c3 = rt::rayColor(
        camera.getRay(0, 0, 0.25, 0.75), world, 5);

    const rt::Color c4 = rt::rayColor(
        camera.getRay(0, 0, 0.75, 0.75), world, 5);

    const rt::Color expected = (c1 + c2 + c3 + c4) / 4.0;

    rt::render(image, camera, world, {2, 5});

    expectColor(image.getPixel(0, 0), expected);

    const rt::Color centerColor =
        rt::rayColor(camera.getRay(0, 0), world, 5);

    EXPECT_GT(
        (image.getPixel(0, 0) - centerColor).length(),
        1e-9
    );
}

TEST(RendererTest, DeterministicRendering) {
    rt::Image image1{16, 12};
    rt::Image image2{16, 12};

    const rt::Camera camera{16, 12};

    rt::HittableList world;

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{0, 0, -1}, 0.5));

    rt::render(image1, camera, world, {4, 5});
    rt::render(image2, camera, world, {4, 5});

    for (std::size_t y = 0; y < image1.getHeight(); ++y) {
        for (std::size_t x = 0; x < image1.getWidth(); ++x) {

            const auto& c1 = image1.getPixel(x, y);
            const auto& c2 = image2.getPixel(x, y);

            EXPECT_EQ(c1.x, c2.x);
            EXPECT_EQ(c1.y, c2.y);
            EXPECT_EQ(c1.z, c2.z);
        }
    }
}
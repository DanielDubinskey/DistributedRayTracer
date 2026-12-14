//
// Created by Daniel on 14/12/2026.
//

#include <gtest/gtest.h>
#include <array>
#include <limits>
#include <stdexcept>
#include "rt/camera.hpp"

namespace {

    void expectVec3(const rt::vec3& v,
                    double x, double y, double z) {
        EXPECT_NEAR(v.x, x, 1e-9);
        EXPECT_NEAR(v.y, y, 1e-9);
        EXPECT_NEAR(v.z, z, 1e-9);
    }

}

TEST(CameraTest, CenterRay) {
    const rt::Camera camera{3, 3};

    const rt::Ray ray = camera.getRay(1, 1);

    expectVec3(ray.getOrigin(), 0.0, 0.0, 0.0);
    expectVec3(ray.getDirection(), 0.0, 0.0, -1.0);
}

TEST(CameraTest, CornerRays) {
    const rt::Camera camera{4, 2};

    expectVec3(camera.getRay(0, 0).getDirection(),
               -1.5, 0.5, -1.0);

    expectVec3(camera.getRay(3, 0).getDirection(),
                1.5, 0.5, -1.0);

    expectVec3(camera.getRay(0, 1).getDirection(),
               -1.5, -0.5, -1.0);

    expectVec3(camera.getRay(3, 1).getDirection(),
                1.5, -0.5, -1.0);
}

TEST(CameraTest, PortraitAspectRatio) {
    const rt::Camera camera{2, 4};

    expectVec3(camera.getRay(0, 0).getDirection(),
               -0.25, 0.75, -1.0);

    expectVec3(camera.getRay(1, 3).getDirection(),
                0.25, -0.75, -1.0);
}

TEST(CameraTest, DefaultOffsets) {
    const rt::Camera camera{4, 4};

    const rt::Ray defaultRay = camera.getRay(1, 2);
    const rt::Ray explicitRay = camera.getRay(1, 2, 0.5, 0.5);

    const auto& direction = explicitRay.getDirection();

    expectVec3(defaultRay.getDirection(),
               direction.x, direction.y, direction.z);
}

TEST(CameraTest, SubpixelSampling) {
    const rt::Camera camera{2, 2};

    expectVec3(camera.getRay(0, 0, 0.25, 0.25).getDirection(),
               -0.75, 0.75, -1.0);

    expectVec3(camera.getRay(0, 0, 0.75, 0.25).getDirection(),
               -0.25, 0.75, -1.0);

    expectVec3(camera.getRay(0, 0, 0.25, 0.75).getDirection(),
               -0.75, 0.25, -1.0);

    expectVec3(camera.getRay(0, 0, 0.75, 0.75).getDirection(),
               -0.25, 0.25, -1.0);
}

TEST(CameraTest, ZeroOffsets) {
    const rt::Camera camera{2, 2};

    const rt::Ray ray = camera.getRay(0, 0, 0.0, 0.0);

    expectVec3(ray.getDirection(), -1.0, 1.0, -1.0);
}

TEST(CameraTest, InvalidDimensions) {
    EXPECT_THROW(rt::Camera(0, 10), std::invalid_argument);
    EXPECT_THROW(rt::Camera(10, 0), std::invalid_argument);
    EXPECT_THROW(rt::Camera(0, 0), std::invalid_argument);
}

TEST(CameraTest, InvalidPixelCoordinates) {
    const rt::Camera camera{4, 3};

    EXPECT_THROW(
        static_cast<void>(camera.getRay(4, 0)),
        std::out_of_range
    );

    EXPECT_THROW(
        static_cast<void>(camera.getRay(0, 3)),
        std::out_of_range
    );

    EXPECT_THROW(
        static_cast<void>(camera.getRay(4, 3)),
        std::out_of_range
    );
}

TEST(CameraTest, InvalidOffsets) {
    const rt::Camera camera{4, 4};

    const std::array<double, 6> invalidOffsets{
        -0.1,
        1.0,
        1.5,
        std::numeric_limits<double>::quiet_NaN(),
        std::numeric_limits<double>::infinity(),
        -std::numeric_limits<double>::infinity()
    };

    for (const double offset : invalidOffsets) {
        EXPECT_THROW(
            static_cast<void>(camera.getRay(0, 0, offset, 0.5)),
            std::out_of_range
        );

        EXPECT_THROW(
            static_cast<void>(camera.getRay(0, 0, 0.5, offset)),
            std::out_of_range
        );
    }
}
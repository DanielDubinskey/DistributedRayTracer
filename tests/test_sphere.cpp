//
// Created by Daniel on 14/12/2026.
//
#include <gtest/gtest.h>
#include <array>
#include <limits>
#include <stdexcept>
#include "rt/sphere.hpp"

namespace {

    void expectVec3(const rt::vec3& v,
                    double x, double y, double z) {
        EXPECT_NEAR(v.x, x, 1e-9);
        EXPECT_NEAR(v.y, y, 1e-9);
        EXPECT_NEAR(v.z, z, 1e-9);
    }

}

TEST(SphereTest, ConstructorAndGetters) {
    const rt::Sphere sphere{{1.0, 2.0, -3.0}, 2.5};

    expectVec3(sphere.getCenter(), 1.0, 2.0, -3.0);
    EXPECT_DOUBLE_EQ(sphere.getRadius(), 2.5);
}

TEST(SphereTest, InvalidRadius) {
    const std::array<double, 5> invalidRadii{
        0.0,
        -1.0,
        std::numeric_limits<double>::infinity(),
        -std::numeric_limits<double>::infinity(),
        std::numeric_limits<double>::quiet_NaN()
    };

    for (const double radius : invalidRadii) {
        EXPECT_THROW(
            rt::Sphere({0, 0, 0}, radius),
            std::invalid_argument
        );
    }
}

TEST(SphereTest, RayMissesSphere) {
    const rt::Sphere sphere{{0, 0, -5}, 1.0};
    const rt::Ray ray{{0, 0, 0}, {0, 1, 0}};

    EXPECT_FALSE(sphere.hit(ray, 0.001, 100.0).has_value());
}

TEST(SphereTest, ClosestIntersection) {
    const rt::Sphere sphere{{0, 0, -5}, 1.0};
    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    const auto hit = sphere.hit(ray, 0.001, 100.0);

    ASSERT_TRUE(hit.has_value());

    EXPECT_DOUBLE_EQ(hit->t, 4.0);
    expectVec3(hit->point, 0, 0, -4);
    expectVec3(hit->normal, 0, 0, 1);
    EXPECT_TRUE(hit->frontFace);
}

TEST(SphereTest, NonNormalizedRayDirection) {
    const rt::Sphere sphere{{0, 0, -5}, 1.0};
    const rt::Ray ray{{0, 0, 0}, {0, 0, -2}};

    const auto hit = sphere.hit(ray, 0.001, 100.0);

    ASSERT_TRUE(hit.has_value());

    EXPECT_DOUBLE_EQ(hit->t, 2.0);
    expectVec3(hit->point, 0, 0, -4);
}

TEST(SphereTest, RayStartsInsideSphere) {
    const rt::Sphere sphere{{0, 0, 0}, 1.0};
    const rt::Ray ray{{0, 0, 0}, {1, 0, 0}};

    const auto hit = sphere.hit(ray, 0.001, 100.0);

    ASSERT_TRUE(hit.has_value());

    EXPECT_DOUBLE_EQ(hit->t, 1.0);
    expectVec3(hit->point, 1, 0, 0);
    expectVec3(hit->normal, -1, 0, 0);

    EXPECT_FALSE(hit->frontFace);
}

TEST(SphereTest, TangentIntersection) {
    const rt::Sphere sphere{{0, 0, -5}, 1.0};
    const rt::Ray ray{{1, 0, 0}, {0, 0, -1}};

    const auto hit = sphere.hit(ray, 0.001, 100.0);

    ASSERT_TRUE(hit.has_value());

    EXPECT_DOUBLE_EQ(hit->t, 5.0);
    expectVec3(hit->point, 1, 0, -5);
    EXPECT_NEAR(hit->normal.length(), 1.0, 1e-9);
    EXPECT_NEAR(hit->normal.dot(ray.getDirection()), 0.0, 1e-9);
}

TEST(SphereTest, SphereBehindRay) {
    const rt::Sphere sphere{{0, 0, 5}, 1.0};
    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    EXPECT_FALSE(sphere.hit(ray, 0.001, 100.0).has_value());
}

TEST(SphereTest, ZeroDirection) {
    const rt::Sphere sphere{{0, 0, -5}, 1.0};
    const rt::Ray ray{{0, 0, 0}, {0, 0, 0}};

    EXPECT_FALSE(sphere.hit(ray, 0.001, 100.0).has_value());
}

TEST(SphereTest, IntersectionBounds) {
    const rt::Sphere sphere{{0, 0, -5}, 1.0};
    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    // Both intersections are outside the interval.
    EXPECT_FALSE(sphere.hit(ray, 0.001, 3.0).has_value());

    // The closest intersection is excluded.
    const auto hit = sphere.hit(ray, 4.0, 100.0);

    ASSERT_TRUE(hit.has_value());

    EXPECT_DOUBLE_EQ(hit->t, 6.0);
    EXPECT_FALSE(hit->frontFace);

    // Both boundaries are exclusive.
    EXPECT_FALSE(sphere.hit(ray, 4.0, 6.0).has_value());
    EXPECT_FALSE(sphere.hit(ray, 0.001, 4.0).has_value());
}

TEST(SphereTest, NormalAt) {
    const rt::Sphere sphere{{1, 2, 3}, 2.0};

    expectVec3(sphere.normalAt({3, 2, 3}), 1, 0, 0);
    expectVec3(sphere.normalAt({1, 4, 3}), 0, 1, 0);
    expectVec3(sphere.normalAt({1, 2, 1}), 0, 0, -1);
}

TEST(SphereTest, MaterialPropagation) {
    const rt::Material material{
        {0.2, 0.4, 0.6},
        0.8,
        64.0,
        0.2,
        0.7,
        1.5
    };

    const rt::Sphere sphere{{0, 0, -5}, 1.0, material};
    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    const auto hit = sphere.hit(ray, 0.001, 100.0);

    ASSERT_TRUE(hit.has_value());

    expectVec3(hit->material.getAlbedo(), 0.2, 0.4, 0.6);

    EXPECT_DOUBLE_EQ(hit->material.getSpecularStrength(), 0.8);
    EXPECT_DOUBLE_EQ(hit->material.getShininess(), 64.0);
    EXPECT_DOUBLE_EQ(hit->material.getReflectivity(), 0.2);
    EXPECT_DOUBLE_EQ(hit->material.getTransparency(), 0.7);
    EXPECT_DOUBLE_EQ(hit->material.getRefractiveIndex(), 1.5);
}

TEST(SphereTest, DefaultMaterial) {
    const rt::Sphere sphere{{0, 0, -5}, 1.0};
    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    const auto hit = sphere.hit(ray, 0.001, 100.0);

    ASSERT_TRUE(hit.has_value());

    expectVec3(hit->material.getAlbedo(), 0.8, 0.2, 0.2);

    EXPECT_DOUBLE_EQ(hit->material.getSpecularStrength(), 0.5);
    EXPECT_DOUBLE_EQ(hit->material.getShininess(), 32.0);
    EXPECT_DOUBLE_EQ(hit->material.getReflectivity(), 0.0);
    EXPECT_DOUBLE_EQ(hit->material.getTransparency(), 0.0);
    EXPECT_DOUBLE_EQ(hit->material.getRefractiveIndex(), 1.5);
}
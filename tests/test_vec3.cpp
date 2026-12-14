//
// Created by Daniel on 10/12/2026.
//

#include <gtest/gtest.h>
#include "rt/vec3.hpp"

TEST(Vec3Test, DefaultConstructor) {
    const rt::vec3 v{};

    EXPECT_DOUBLE_EQ(v.x, 0.0);
    EXPECT_DOUBLE_EQ(v.y, 0.0);
    EXPECT_DOUBLE_EQ(v.z, 0.0);
}

TEST(Vec3Test, ParameterizedConstructor) {
    const rt::vec3 v{1.5,-2.5,0};

    EXPECT_DOUBLE_EQ(v.x, 1.5);
    EXPECT_DOUBLE_EQ(v.y, -2.5);
    EXPECT_DOUBLE_EQ(v.z, 0.0);
}

TEST(Vec3Test, Addition) {
    const rt::vec3 v{1.5,-2.5,0};
    const rt::vec3 u{0.123,1.125,1.1};
    const rt::vec3 w = v+u;

    EXPECT_DOUBLE_EQ(w.x, 1.623);
    EXPECT_DOUBLE_EQ(w.y, -1.375);
    EXPECT_DOUBLE_EQ(w.z, 1.1);
}

TEST(Vec3Test, Subtraction) {
    const rt::vec3 v{1.5,-2.5,0};
    const rt::vec3 u{0.75,1.25,-0.3};

    const rt::vec3 w = v-u;

    EXPECT_DOUBLE_EQ(w.x, 0.75);
    EXPECT_DOUBLE_EQ(w.y, -3.75);
    EXPECT_DOUBLE_EQ(w.z, 0.3);
}

namespace {

    void expectVec3(const rt::vec3& v,
                    double x, double y, double z) {
        EXPECT_DOUBLE_EQ(v.x, x);
        EXPECT_DOUBLE_EQ(v.y, y);
        EXPECT_DOUBLE_EQ(v.z, z);
    }

}

// Arithmetic operators

TEST(Vec3Test, UnaryNegation) {
    const rt::vec3 v{1.5, -2.5, 3.0};

    expectVec3(-v, -1.5, 2.5, -3.0);
}

TEST(Vec3Test, ScalarMultiplication) {
    const rt::vec3 v{1.0, -2.0, 3.0};

    expectVec3(v * 2.0, 2.0, -4.0, 6.0);
    expectVec3(2.0 * v, 2.0, -4.0, 6.0);
    expectVec3(v * 0.0, 0.0, 0.0, 0.0);
    expectVec3(v * -1.0, -1.0, 2.0, -3.0);
}

TEST(Vec3Test, ScalarDivision) {
    const rt::vec3 v{2.0, -4.0, 6.0};

    expectVec3(v / 2.0, 1.0, -2.0, 3.0);
    expectVec3(v / -2.0, -1.0, 2.0, -3.0);
}

TEST(Vec3Test, DivisionByZero) {
    const rt::vec3 v{1.0, 2.0, 3.0};
    rt::vec3 u{1.0, 2.0, 3.0};

    EXPECT_THROW(static_cast<void>(v / 0.0), std::domain_error);
    EXPECT_THROW(u /= 0.0, std::domain_error);
}

// Compound operators

TEST(Vec3Test, CompoundAddition) {
    rt::vec3 v{1.0, 2.0, 3.0};
    const rt::vec3 u{2.0, -4.0, 5.0};

    v += u;

    expectVec3(v, 3.0, -2.0, 8.0);
}

TEST(Vec3Test, CompoundSubtraction) {
    rt::vec3 v{1.0, 2.0, 3.0};
    const rt::vec3 u{2.0, -4.0, 5.0};

    v -= u;

    expectVec3(v, -1.0, 6.0, -2.0);
}

TEST(Vec3Test, CompoundMultiplication) {
    rt::vec3 v{1.0, -2.0, 3.0};

    v *= 3.0;

    expectVec3(v, 3.0, -6.0, 9.0);
}

TEST(Vec3Test, CompoundDivision) {
    rt::vec3 v{4.0, -8.0, 12.0};

    v /= 4.0;

    expectVec3(v, 1.0, -2.0, 3.0);
}

// Vector mathematics

TEST(Vec3Test, LengthSquared) {
    const rt::vec3 v{2.0, -3.0, 6.0};

    EXPECT_DOUBLE_EQ(v.lengthSquared(), 49.0);
}

TEST(Vec3Test, Length) {
    const rt::vec3 v{2.0, -3.0, 6.0};

    EXPECT_DOUBLE_EQ(v.length(), 7.0);
}

TEST(Vec3Test, Normalization) {
    const rt::vec3 v{3.0, 4.0, 0.0};
    const rt::vec3 normalized = v.normalized();

    expectVec3(normalized, 0.6, 0.8, 0.0);

    EXPECT_NEAR(normalized.length(), 1.0, 1e-9);
}

TEST(Vec3Test, DotProduct) {
    const rt::vec3 v{1.0, 2.0, 3.0};
    const rt::vec3 u{4.0, -5.0, 6.0};

    EXPECT_DOUBLE_EQ(v.dot(u), 12.0);

    const rt::vec3 x{1.0, 0.0, 0.0};
    const rt::vec3 y{0.0, 1.0, 0.0};

    EXPECT_DOUBLE_EQ(x.dot(y), 0.0);
}

// Optical operations

TEST(Vec3Test, Reflection) {
    const rt::vec3 incoming{0.6, -0.8, 0.0};
    const rt::vec3 normal{0.0, 1.0, 0.0};

    const rt::vec3 reflected = incoming.reflect(normal);

    expectVec3(reflected, 0.6, 0.8, 0.0);

    EXPECT_NEAR(reflected.length(), 1.0, 1e-9);
}

TEST(Vec3Test, Refraction) {
    const rt::vec3 incoming{0.6, -0.8, 0.0};
    const rt::vec3 normal{0.0, 1.0, 0.0};

    const double eta = 1.0 / 1.5;

    const auto refracted = incoming.refract(normal, eta);

    ASSERT_TRUE(refracted.has_value());

    EXPECT_NEAR(refracted->x, 0.4, 1e-9);
    EXPECT_NEAR(refracted->y, -std::sqrt(0.84), 1e-9);
    EXPECT_NEAR(refracted->z, 0.0, 1e-9);

    EXPECT_NEAR(refracted->length(), 1.0, 1e-9);
}

TEST(Vec3Test, TotalInternalReflection) {
    const rt::vec3 incoming{0.8, -0.6, 0.0};
    const rt::vec3 normal{0.0, 1.0, 0.0};

    const double eta = 1.5;

    const auto refracted = incoming.refract(normal, eta);

    EXPECT_FALSE(refracted.has_value());
}

//
// Created by Daniel on 14/12/2026.
//

#include <gtest/gtest.h>
#include "rt/ray.hpp"

namespace {

    void expectVec3(const rt::vec3& v,
                    double x, double y, double z) {
        EXPECT_DOUBLE_EQ(v.x, x);
        EXPECT_DOUBLE_EQ(v.y, y);
        EXPECT_DOUBLE_EQ(v.z, z);
    }

}

TEST(RayTest, ConstructorAndGetters) {
    const rt::Ray ray{
            {1.0, 2.0, 3.0},
            {4.0, -5.0, 6.0}
    };

    expectVec3(ray.getOrigin(), 1.0, 2.0, 3.0);
    expectVec3(ray.getDirection(), 4.0, -5.0, 6.0);
}

TEST(RayTest, AtZero) {
    const rt::Ray ray{{1, 2, 3}, {4, -5, 6}};

    expectVec3(ray.at(0.0), 1.0, 2.0, 3.0);
}

TEST(RayTest, AtPositiveT) {
    const rt::Ray ray{{1, 2, 3}, {4, -5, 6}};

    expectVec3(ray.at(2.0), 9.0, -8.0, 15.0);
}

TEST(RayTest, AtNegativeT) {
    const rt::Ray ray{{1, 2, 3}, {4, -5, 6}};

    expectVec3(ray.at(-2.0), -7.0, 12.0, -9.0);
}
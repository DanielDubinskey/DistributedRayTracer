//
// Created by Daniel on 27/12/2026.
//
#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

#include "rt/material.hpp"

namespace {

    void expectMaterial(
        const rt::Material& material,
        const rt::Color& albedo,
        double specularStrength,
        double shininess,
        double reflectivity,
        double transparency,
        double refractiveIndex
    ) {
        EXPECT_DOUBLE_EQ(material.getAlbedo().x, albedo.x);
        EXPECT_DOUBLE_EQ(material.getAlbedo().y, albedo.y);
        EXPECT_DOUBLE_EQ(material.getAlbedo().z, albedo.z);
        EXPECT_DOUBLE_EQ(material.getSpecularStrength(), specularStrength);
        EXPECT_DOUBLE_EQ(material.getShininess(), shininess);
        EXPECT_DOUBLE_EQ(material.getReflectivity(), reflectivity);
        EXPECT_DOUBLE_EQ(material.getTransparency(), transparency);
        EXPECT_DOUBLE_EQ(material.getRefractiveIndex(), refractiveIndex);
    }

}

TEST(MaterialTest, DefaultConstructor) {
    const rt::Material material{};

    expectMaterial(material, {0, 0, 0}, 0.5, 32.0, 0.0, 0.0, 1.5);
}

TEST(MaterialTest, ValidCustomMaterial) {
    const rt::Material material{
        {0.2, 0.4, 0.6}, 0.8, 64.0, 0.2, 0.7, 1.33
    };

    expectMaterial(material, {0.2, 0.4, 0.6},
                   0.8, 64.0, 0.2, 0.7, 1.33);
}

TEST(MaterialTest, InvalidAlbedo) {
    for (double value : {-0.1, 1.1}) {
        EXPECT_THROW(rt::Material({value, 0.5, 0.5}),
                     std::invalid_argument);

        EXPECT_THROW(rt::Material({0.5, value, 0.5}),
                     std::invalid_argument);

        EXPECT_THROW(rt::Material({0.5, 0.5, value}),
                     std::invalid_argument);
    }
}

TEST(MaterialTest, InvalidSpecularStrength) {
    EXPECT_THROW(rt::Material({}, -0.1), std::invalid_argument);
    EXPECT_THROW(rt::Material({}, 1.1), std::invalid_argument);
}

TEST(MaterialTest, InvalidShininess) {
    EXPECT_THROW(rt::Material({}, 0.5, 0.0), std::invalid_argument);
    EXPECT_THROW(rt::Material({}, 0.5, -1.0), std::invalid_argument);
}

TEST(MaterialTest, InvalidReflectivity) {
    EXPECT_THROW(rt::Material({}, 0.5, 32.0, -0.1),
                 std::invalid_argument);

    EXPECT_THROW(rt::Material({}, 0.5, 32.0, 1.1),
                 std::invalid_argument);
}

TEST(MaterialTest, InvalidTransparency) {
    EXPECT_THROW(rt::Material({}, 0.5, 32.0, 0.0, -0.1),
                 std::invalid_argument);

    EXPECT_THROW(rt::Material({}, 0.5, 32.0, 0.0, 1.1),
                 std::invalid_argument);
}

TEST(MaterialTest, InvalidRefractiveIndex) {
    EXPECT_THROW(rt::Material({}, 0.5, 32.0, 0.0, 0.0, 0.0),
                 std::invalid_argument);

    EXPECT_THROW(rt::Material({}, 0.5, 32.0, 0.0, 0.0, -1.0),
                 std::invalid_argument);
}

TEST(MaterialTest, InvalidBlendingCoefficients) {
    EXPECT_THROW(rt::Material({}, 0.5, 32.0, 0.6, 0.5),
                 std::invalid_argument);

    EXPECT_THROW(rt::Material({}, 0.5, 32.0, 1.0, 1.0),
                 std::invalid_argument);
}

TEST(MaterialTest, NonFiniteValues) {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double inf = std::numeric_limits<double>::infinity();

    for (double value : {nan, inf, -inf}) {
        // Albedo
        EXPECT_THROW(rt::Material({value, 0.5, 0.5}),
                     std::invalid_argument);
        EXPECT_THROW(rt::Material({0.5, value, 0.5}),
                     std::invalid_argument);
        EXPECT_THROW(rt::Material({0.5, 0.5, value}),
                     std::invalid_argument);

        // Specular strength
        EXPECT_THROW(rt::Material({}, value),
                     std::invalid_argument);

        // Shininess
        EXPECT_THROW(rt::Material({}, 0.5, value),
                     std::invalid_argument);

        // Reflectivity
        EXPECT_THROW(rt::Material({}, 0.5, 32.0, value),
                     std::invalid_argument);

        // Transparency
        EXPECT_THROW(rt::Material({}, 0.5, 32.0, 0.0, value),
                     std::invalid_argument);

        // Refractive index
        EXPECT_THROW(rt::Material({}, 0.5, 32.0, 0.0, 0.0, value),
                     std::invalid_argument);
    }
}

TEST(MaterialTest, ValidBoundaryValues) {
    // Matte black
    EXPECT_NO_THROW(rt::Material({0, 0, 0}, 0.0, 1.0));

    // Perfect mirror
    EXPECT_NO_THROW(rt::Material({1, 1, 1}, 1.0, 32.0, 1.0));

    // Fully transparent
    EXPECT_NO_THROW(rt::Material({}, 0.0, 32.0, 0.0, 1.0));

    // Reflectivity + transparency equals exactly 1
    EXPECT_NO_THROW(rt::Material({}, 0.5, 32.0, 0.5, 0.5));
}

TEST(MaterialTest, CopyAssignment) {
    const rt::Material original{
        {0.2, 0.4, 0.6}, 0.8, 64.0, 0.2, 0.7, 1.33
    };

    rt::Material copy{};
    copy = original;

    expectMaterial(copy, {0.2, 0.4, 0.6},
                   0.8, 64.0, 0.2, 0.7, 1.33);
}
#include <iostream>
#include <iostream>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include "rt/Vec3.hpp"
#include "rt/camera.hpp"

constexpr double EPSILON = 1e-9;

bool almostEqual(double a, double b) {
    return std::abs(a - b) < EPSILON;
}

void assertVec3(const rt::Vec3& actual, const rt::Vec3& expected) {
    assert(almostEqual(actual.x, expected.x));
    assert(almostEqual(actual.y, expected.y));
    assert(almostEqual(actual.z, expected.z));
}

void testCamera() {
    const rt::Camera camera{3, 3};

    // Center pixel
    assertVec3(camera.getRay(1, 1).getDirection(), {0, 0, -1});

    // Four corners
    assertVec3(camera.getRay(0, 0).getDirection(),
               {-2.0 / 3, 2.0 / 3, -1});

    assertVec3(camera.getRay(2, 0).getDirection(),
               {2.0 / 3, 2.0 / 3, -1});

    assertVec3(camera.getRay(0, 2).getDirection(),
               {-2.0 / 3, -2.0 / 3, -1});

    assertVec3(camera.getRay(2, 2).getDirection(),
               {2.0 / 3, -2.0 / 3, -1});

    // Ray origin
    assertVec3(camera.getRay(0, 0).getOrigin(), {0, 0, 0});

    // Rectangular viewport
    const rt::Camera wideCamera{4, 2};
    assertVec3(wideCamera.getRay(0, 0).getDirection(),
               {-1.5, 0.5, -1});

    // Invalid pixel coordinates
    bool exceptionThrown = false;
    try {
        static_cast<void>(camera.getRay(3, 0));
    } catch (const std::out_of_range&) {
        exceptionThrown = true;
    }
    assert(exceptionThrown);

    // Invalid dimensions
    exceptionThrown = false;
    try {
        rt::Camera invalid{0, 3};
    } catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }
    assert(exceptionThrown);

    // Compile-time evaluation
    constexpr rt::Camera c{3, 3};
    static_assert(c.getRay(1, 1).getDirection().z == -1.0);

    std::cout << "[PASS] Camera operations\n";
}

int main() {
    testCamera();
    return 0;
}
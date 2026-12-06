#include <iostream>
#include <iostream>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include "rt/Vec3.hpp"
#include "rt/camera.hpp"
#include "rt/image.hpp"
#include "rt/ppm_writer.hpp"
#include "rt/renderer.hpp"
#include "rt/sphere.hpp"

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
void testNormalization() {
    const rt::Vec3 v{3, 4, 0};
    const rt::Vec3 unit = v.normalized();

    assertVec3(unit, {0.6, 0.8, 0});
    assert(almostEqual(unit.length(), 1.0));
    assertVec3(v, {3, 4, 0});

    bool exceptionThrown = false;

    try {
        static_cast<void>(rt::Vec3{}.normalized());
    } catch (const std::domain_error&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    std::cout << "[PASS] Vector normalization\n";
}
void generateSkyBackground() {
    constexpr std::size_t width = 640;
    constexpr std::size_t height = 360;

    rt::Image image{width, height};
    rt::Camera camera{width, height};

    const rt::Sphere sphere{{0, 0, -1}, 0.5};

    for (std::size_t y = 0; y < height; ++y) {
        for (std::size_t x = 0; x < width; ++x) {
            const rt::Ray ray = camera.getRay(x, y);
            const rt::Color color = rt::rayColor(ray, sphere);
            image.setPixel(x, y, color);
        }
    }

    rt::writePPM(image, "sky.ppm");

    std::cout << "[PASS] Sky background generated\n";
}
void testDotProduct() {
    constexpr rt::Vec3 a{1, 2, 3};
    constexpr rt::Vec3 b{4, 5, 6};
    constexpr rt::Vec3 x{1, 0, 0};
    constexpr rt::Vec3 y{0, 1, 0};

    static_assert(a.dot(b) == 32.0);
    static_assert(a.dot(b) == b.dot(a));
    static_assert(x.dot(y) == 0.0);
    static_assert(x.dot(-x) == -1.0);
    static_assert(a.dot(rt::Vec3{}) == 0.0);
    static_assert(a.lengthSquared() == 14.0);

    std::cout << "[PASS] Dot product\n";
}
void testSphere() {
    const rt::Sphere sphere{{0, 0, -1}, 0.5};

    // Direct hit
    assert(sphere.hit(rt::Ray{{0, 0, 0}, {0, 0, -1}}));

    // Miss
    assert(!sphere.hit(rt::Ray{{0, 0, 0}, {0, 1, -1}}));

    // Sphere behind the ray
    assert(!sphere.hit(rt::Ray{{0, 0, 0}, {0, 0, 1}}));

    // Ray originating inside the sphere
    assert(sphere.hit(rt::Ray{{0, 0, -1}, {1, 0, 0}}));

    // Tangent ray
    assert(sphere.hit(rt::Ray{{0.5, 0, 0}, {0, 0, -1}}));

    // Non-normalized direction
    assert(sphere.hit(rt::Ray{{0, 0, 0}, {0, 0, -5}}));

    // Zero direction
    assert(!sphere.hit(rt::Ray{{0, 0, 0}, {0, 0, 0}}));

    // Invalid radii
    for (double radius : {
        0.0,
        -1.0,
        std::numeric_limits<double>::infinity(),
        std::numeric_limits<double>::quiet_NaN()
    }) {
        bool exceptionThrown = false;

        try {
            rt::Sphere invalid{{0, 0, 0}, radius};
        } catch (const std::invalid_argument&) {
            exceptionThrown = true;
        }

        assert(exceptionThrown);
    }

    std::cout << "[PASS] Sphere operations\n";
}
void testHitRecord() {
    const rt::Sphere sphere{{0, 0, -1}, 0.5};

    // Direct intersection
    auto hit = sphere.hit(rt::Ray{{0, 0, 0}, {0, 0, -1}});

    assert(hit.has_value());
    assert(almostEqual(hit->t, 0.5));
    assertVec3(hit->point, {0, 0, -0.5});
    assertVec3(hit->normal, {0, 0, 1});

    // Ray originating inside the sphere
    hit = sphere.hit(rt::Ray{{0, 0, -1}, {1, 0, 0}});

    assert(hit.has_value());
    assert(almostEqual(hit->t, 0.5));
    assertVec3(hit->point, {0.5, 0, -1});
    assertVec3(hit->normal, {1, 0, 0});

    // Verify unit normal
    assert(almostEqual(hit->normal.length(), 1.0));

    // Non-normalized ray
    hit = sphere.hit(rt::Ray{{0, 0, 0}, {0, 0, -2}});

    assert(hit.has_value());
    assert(almostEqual(hit->t, 0.25));
    assertVec3(hit->point, {0, 0, -0.5});

    // Tangent ray
    hit = sphere.hit(rt::Ray{{0.5, 0, 0}, {0, 0, -1}});

    assert(hit.has_value());
    assert(almostEqual(hit->t, 1.0));
    assertVec3(hit->normal, {1, 0, 0});

    // Miss
    hit = sphere.hit(rt::Ray{{0, 0, 0}, {0, 1, 0}});
    assert(!hit.has_value());

    std::cout << "[PASS] HitRecord operations\n";
}

int main() {
    testHitRecord();
    return 0;
}
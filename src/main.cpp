#include <iostream>
#include <iostream>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include "rt/Vec3.hpp"
#include "rt/camera.hpp"
#include "rt/hittable_list.hpp"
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
void testIntersectionInterval() {
    const rt::Sphere sphere{{0, 0, -1}, 0.5};
    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    // Both roots valid — select closest
    auto hit = sphere.hit(ray, 0.0, 10.0);
    assert(hit.has_value());
    assert(almostEqual(hit->t, 0.5));

    // First root excluded — select second
    hit = sphere.hit(ray, 1.0, 10.0);
    assert(hit.has_value());
    assert(almostEqual(hit->t, 1.5));

    // Both roots excluded
    assert(!sphere.hit(ray, 2.0, 10.0));
    assert(!sphere.hit(ray, 0.0, 0.4));

    // Exclusive boundaries
    assert(!sphere.hit(ray, 0.5, 1.5));

    // Only first root valid
    hit = sphere.hit(ray, 0.0, 1.0);
    assert(hit.has_value());
    assert(almostEqual(hit->t, 0.5));

    // Invalid interval
    assert(!sphere.hit(ray, 2.0, 1.0));

    // Negative interval — caller controls the range
    const rt::Ray reverseRay{{0, 0, 0}, {0, 0, 1}};
    hit = sphere.hit(reverseRay, -2.0, 0.0);
    assert(hit.has_value());
    assert(almostEqual(hit->t, -1.5));

    std::cout << "[PASS] Intersection intervals\n";
}
void renderScene() {
    constexpr std::size_t width = 640;
    constexpr std::size_t height = 360;

    rt::Image image{width, height};
    const rt::Camera camera{width, height};

    rt::HittableList world;

    world.add(std::make_unique<rt::Sphere>(
        rt::Vec3{0, 0, -1}, 0.5,
        rt::Material{{0.8, 0.8, 0.8}, 0.5, 32.0, 0.1, 0.9, 1.5}));

    world.add(std::make_unique<rt::Sphere>(
        rt::Vec3{-1, 0, -2}, 0.5,
        rt::Material{{0.2, 0.8, 0.2}, 0.0, 1.0}));

    world.add(std::make_unique<rt::Sphere>(
        rt::Vec3{1, 0, -2}, 0.5,
        rt::Material{{0.2, 0.2, 0.8}, 0.9, 128.0}));

    world.add(std::make_unique<rt::Sphere>(
        rt::Vec3{0, -100.5, -1}, 100.0,
        rt::Material{{0.7, 0.7, 0.7}, 0.0, 1.0}));

    for (std::size_t y = 0; y < height; ++y) {
        for (std::size_t x = 0; x < width; ++x) {
            const rt::Ray ray = camera.getRay(x, y);
            const rt::Color color = rt::rayColor(ray, world);

            image.setPixel(x, y, color);
        }
    }

    rt::writePPM(image, "scene.ppm");

    std::cout << "[PASS] Scene rendered successfully\n";
}
void testHittableList() {
    rt::HittableList world;

    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    // Empty world
    assert(!world.hit(ray, 0.001, 100.0));

    // Add distant sphere first
    world.add(std::make_unique<rt::Sphere>(
        rt::Vec3{0, 0, -5}, 1.0));

    // Add closer sphere
    world.add(std::make_unique<rt::Sphere>(
        rt::Vec3{0, 0, -2}, 0.5));

    auto hit = world.hit(ray, 0.001, 100.0);

    assert(hit.has_value());
    assert(almostEqual(hit->t, 1.5));

    // Reverse insertion order
    world.clear();

    world.add(std::make_unique<rt::Sphere>(
        rt::Vec3{0, 0, -2}, 0.5));

    world.add(std::make_unique<rt::Sphere>(
        rt::Vec3{0, 0, -5}, 1.0));

    hit = world.hit(ray, 0.001, 100.0);

    assert(hit.has_value());
    assert(almostEqual(hit->t, 1.5));

    // Exclude closer sphere
    hit = world.hit(ray, 3.0, 100.0);

    assert(hit.has_value());
    assert(almostEqual(hit->t, 4.0));

    // Clear collection
    world.clear();
    assert(!world.hit(ray, 0.001, 100.0));

    // Reject null pointers
    bool exceptionThrown = false;

    try {
        world.add(nullptr);
    } catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    std::cout << "[PASS] HittableList operations\n";
}
void testReflection() {
    constexpr rt::Vec3 normal{0, 1, 0};

    constexpr auto r1 = rt::Vec3{1, -1, 0}.reflect(normal);
    static_assert(r1.x == 1 && r1.y == 1 && r1.z == 0);

    constexpr auto r2 = rt::Vec3{0, -1, 0}.reflect(normal);
    static_assert(r2.x == 0 && r2.y == 1 && r2.z == 0);

    constexpr auto r3 = rt::Vec3{1, 0, 0}.reflect(normal);
    static_assert(r3.x == 1 && r3.y == 0 && r3.z == 0);

    std::cout << "[PASS] Vector reflection\n";
}
void testFrontFace() {
    const rt::Sphere sphere{{0, 0, -1}, 0.5};

    // Ray entering the sphere
    auto hit = sphere.hit(
        rt::Ray{{0, 0, 0}, {0, 0, -1}}, 0.001, 100.0
    );

    assert(hit.has_value());
    assert(hit->frontFace);
    assertVec3(hit->normal, {0, 0, 1});

    // Ray exiting the sphere
    hit = sphere.hit(
        rt::Ray{{0, 0, -1}, {1, 0, 0}}, 0.001, 100.0
    );

    assert(hit.has_value());
    assert(!hit->frontFace);
    assertVec3(hit->normal, {-1, 0, 0});

    // Tangent ray
    hit = sphere.hit(
        rt::Ray{{0.5, 0, 0}, {0, 0, -1}}, 0.001, 100.0
    );

    assert(hit.has_value());
    assert(!hit->frontFace);
    assertVec3(hit->normal, {-1, 0, 0});

    std::cout << "[PASS] Surface orientation\n";
}
void testRefraction() {
    const rt::Vec3 normal{0, 1, 0};

    // Perpendicular incidence: air to glass
    auto result = rt::Vec3{0, -1, 0}.refract(normal, 1.0 / 1.5);

    assert(result.has_value());
    assertVec3(*result, {0, -1, 0});

    // Angled incidence: air to glass
    const rt::Vec3 incoming{0.6, -0.8, 0};

    result = incoming.refract(normal, 1.0 / 1.5);

    assert(result.has_value());
    assertVec3(*result, {0.4, -std::sqrt(0.84), 0});
    assert(almostEqual(result->length(), 1.0));

    // Identical refractive indices: no bending
    result = incoming.refract(normal, 1.0);

    assert(result.has_value());
    assertVec3(*result, incoming);

    // Glass to air: successful refraction
    result = incoming.refract(normal, 1.5);

    assert(result.has_value());
    assertVec3(*result, {0.9, -std::sqrt(0.19), 0});

    // Total internal reflection: glass to air
    result = rt::Vec3{0.8, -0.6, 0}.refract(normal, 1.5);

    assert(!result.has_value());

    std::cout << "[PASS] Vector refraction\n";
}

int main() {
    renderScene();
    return 0;
}

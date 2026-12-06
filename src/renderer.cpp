//
// Created by Daniel on 05/12/2026.
//

#include "../include/rt/renderer.hpp"

#include "rt/sphere.hpp"

rt::Color rt::rayColor(const Ray &ray, const Sphere& sphere) {
    if (const std::optional<double> intersection = sphere.hit(ray)) {
        const Vec3 intersectionPoint = ray.at(*intersection);
        const Vec3 normal = sphere.normalAt(intersectionPoint);
        return (normal + Vec3(1,1,1))/2;

    }
    const Vec3 dirNormalized(ray.getDirection().normalized());
    const double blendingFactor = 0.5*(dirNormalized.y+1);

    constexpr Color white{1.0, 1.0, 1.0};
    constexpr Color blue{0.5, 0.7, 1.0};

    return (1.0-blendingFactor)*white + blendingFactor*blue;
}

//
// Created by Daniel on 05/12/2026.
//

#include "../include/rt/renderer.hpp"

#include "rt/sphere.hpp"

rt::Color rt::rayColor(const Ray &ray, const Sphere& sphere) {
    if (sphere.hit(ray)) {
        return {1.0, 0.0, 0.0};
    }
    const Vec3 dirNormalized(ray.getDirection().normalized());
    const double blendingFactor = 0.5*(dirNormalized.y+1);

    constexpr Color white(1.0,1.0,1.0);
    constexpr Color blue(0.5,0.7,1.0);

    return Color((1.0-blendingFactor)*white + blendingFactor*blue);
}

//
// Created by Daniel on 05/12/2026.
//

#include "../include/rt/renderer.hpp"
#include "rt/hittable.hpp"

rt::Color rt::rayColor(const Ray &ray, const Hittable& object) {
    if (const auto record = object.hit(ray, 0.001, std::numeric_limits<double>::infinity())) {
        return (record->normal + Vec3(1,1,1))/2;

    }
    const Vec3 dirNormalized(ray.getDirection().normalized());
    const double blendingFactor = 0.5*(dirNormalized.y+1);

    constexpr Color white{1.0, 1.0, 1.0};
    constexpr Color blue{0.5, 0.7, 1.0};

    return (1.0-blendingFactor)*white + blendingFactor*blue;
}

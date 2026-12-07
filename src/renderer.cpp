//
// Created by Daniel on 05/12/2026.
//

#include "rt/renderer.hpp"
#include "rt/hittable.hpp"

#include <algorithm>
#include <limits>
#include <cmath>

namespace rt {
    namespace {

        Color calculateBackground(const Ray& ray) {
            const Vec3 dirNormalized = ray.getDirection().normalized();
            const double blendingFactor = 0.5 * (dirNormalized.y + 1.0);

            constexpr Color white{1.0, 1.0, 1.0};
            constexpr Color blue{0.5, 0.7, 1.0};

            return (1.0 - blendingFactor) * white
                + blendingFactor * blue;
        }

        Color calculateLocalLighting(const Ray& ray, const HitRecord& record, const Hittable& world) {
            constexpr double ambient = 0.15;
            static const Vec3 lightDirection = Vec3{-1, 1, 1}.normalized();

            const Color& baseColor = record.material.albedo;

            double diffuseIntensity = std::max(
                0.0, record.normal.dot(lightDirection)
            );

            const Ray shadowRay{record.point, lightDirection};

            const bool inShadow = world.hit(
                shadowRay,
                0.001,
                std::numeric_limits<double>::infinity()
            ).has_value();

            if (inShadow) {
                diffuseIntensity = 0.0;
            }

            double specularIntensity = 0.0;

            if (!inShadow && diffuseIntensity > 0.0) {
                const Vec3 viewDirection =
                    -ray.getDirection().normalized();

                const Vec3 reflectedLight =
                    (-lightDirection).reflect(record.normal);

                specularIntensity = record.material.specularStrength *
                    std::pow(
                        std::max(0.0, reflectedLight.dot(viewDirection)),
                        record.material.shininess
                    );
            }

            const double finalIntensity =
                ambient + (1.0 - ambient) * diffuseIntensity;

            return finalIntensity * baseColor
                + specularIntensity * Color{1.0, 1.0, 1.0};
        }

        Color calculateReflection(const Ray& ray, const HitRecord& record, const Hittable& world, int depth) {
            const Vec3 reflectedDirection =
                ray.getDirection().normalized().reflect(record.normal);

            const Ray reflectedRay{record.point, reflectedDirection};

            return rayColor(reflectedRay, world, depth - 1);
        }
    }

    Color rayColor(const Ray& ray, const Hittable& world, int depth) {
        if (depth <= 0) {
            return Color{0, 0, 0};
        }

        const auto record = world.hit(ray, 0.001, std::numeric_limits<double>::infinity());

        if (!record) {
            return calculateBackground(ray);
        }

        const Color localColor = calculateLocalLighting(ray, *record, world);

        const double reflectivity = record->material.reflectivity;

        if (reflectivity == 0.0) {
            return localColor;
        }

        const Color reflectedColor = calculateReflection(ray, *record, world, depth);

        return (1.0 - reflectivity) * localColor + reflectivity * reflectedColor;
    }
}
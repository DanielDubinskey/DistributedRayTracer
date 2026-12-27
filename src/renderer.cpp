//
// Created by Daniel on 05/12/2026.
//

#include "rt/renderer.hpp"
#include "rt/hittable.hpp"

#include <algorithm>
#include <limits>
#include <cmath>

#include "rt/camera.hpp"

namespace rt {
    namespace {

        Color calculateBackground(const Ray& ray) {
            const vec3 dirNormalized = ray.getDirection().normalized();
            const double blendingFactor = 0.5 * (dirNormalized.y + 1.0);

            constexpr Color white{1.0, 1.0, 1.0};
            constexpr Color blue{0.5, 0.7, 1.0};

            return (1.0 - blendingFactor) * white
                + blendingFactor * blue;
        }

        Color calculateLocalLighting(const Ray& ray, const HitRecord& record, const Hittable& world) {
            constexpr double ambient = 0.15;
            static const vec3 lightDirection = vec3{-1, 1, 1}.normalized();

            const Color& baseColor = record.material.getAlbedo();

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
                const vec3 viewDirection =
                    -ray.getDirection().normalized();

                const vec3 reflectedLight =
                    (-lightDirection).reflect(record.normal);

                specularIntensity = record.material.getSpecularStrength() *
                    std::pow(
                        std::max(0.0, reflectedLight.dot(viewDirection)),
                        record.material.getShininess()
                    );
            }

            const double finalIntensity =
                ambient + (1.0 - ambient) * diffuseIntensity;

            return finalIntensity * baseColor
                + specularIntensity * Color{1.0, 1.0, 1.0};
        }

        Color calculateReflection(const Ray& ray, const HitRecord& record, const Hittable& world, int depth) {
            const vec3 reflectedDirection =
                ray.getDirection().normalized().reflect(record.normal);

            const Ray reflectedRay{record.point, reflectedDirection};

            return rayColor(reflectedRay, world, depth - 1);
        }

        Color calculateRefraction(const Ray& ray, const HitRecord& record, const Hittable& world, int depth) {
            const double eta = record.frontFace? 1.0 / record.material.getRefractiveIndex() : record.material.getRefractiveIndex();
            const vec3 incomingDirection  = ray.getDirection().normalized();
            const auto refractedDirection = incomingDirection .refract(record.normal, eta);
            if (!refractedDirection) {
                return calculateReflection(ray, record, world, depth);
            }
            const Ray refractedRay{record.point, *refractedDirection};
            return rayColor(refractedRay, world, depth - 1);

        }

        Color samplePixel(const Camera& camera, const Hittable& world, const std::size_t x, const std::size_t y, const std::size_t samplesPerAxis,const int depth) {
            Color accumulator{0,0,0};
            for (std::size_t sy = 0; sy < samplesPerAxis; ++sy) {
                const double offsetY = (sy + 0.5) / samplesPerAxis;

                for (std::size_t sx = 0; sx < samplesPerAxis; ++sx) {
                    const double offsetX = (sx + 0.5) / samplesPerAxis;
                    const Ray ray = camera.getRay(x, y, offsetX, offsetY);
                    accumulator += rayColor(ray, world, depth);
                }
            }

            const double totalSamples = static_cast<double>(samplesPerAxis) * samplesPerAxis;

            return accumulator / totalSamples;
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

        const double reflectivity = record->material.getReflectivity();
        const double transparency = record->material.getTransparency();


        const Color reflectedColor = reflectivity > 0? calculateReflection(ray, *record, world, depth) : Color{0, 0, 0};
        const Color refractedColor = transparency > 0? calculateRefraction(ray, *record, world, depth) : Color{0, 0, 0};

        return (1.0 - reflectivity - transparency) * localColor + reflectivity * reflectedColor + transparency * refractedColor;
    }

    void render(Image &image, const Camera &camera, const Hittable &world, const std::size_t samplesPerAxis, const int depth) {
        if (samplesPerAxis == 0) {
            throw std::invalid_argument("samplesPerAxis must be greater than zero");
        }
        for (std::size_t y = 0; y < image.getHeight(); ++y) {
            for (std::size_t x = 0; x < image.getWidth(); ++x) {
                const Color pixelColor = samplePixel(camera, world, x, y, samplesPerAxis, depth);
                image.setPixel(x, y, pixelColor);
            }
        }
    }
}

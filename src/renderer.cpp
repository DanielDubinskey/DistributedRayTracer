#include "rt/renderer.hpp"
#include "rt/scene.hpp"
#include "rt/hit_record.hpp"

#include <algorithm>
#include <limits>
#include <cmath>
#include <cstddef>

namespace rt {
    namespace {

        /**
         * @brief Calculates the sky background color.
         *
         * Blends white and light blue according to the normalized
         * ray's vertical direction.
         *
         * Used when a ray does not intersect any scene geometry.
         *
         * @param ray Ray used to determine the background color.
         * @return Interpolated sky color.
         */
        Color calculateBackground(const Ray& ray) {
            const vec3 dirNormalized = ray.getDirection().normalized();
            const double blendingFactor = 0.5 * (dirNormalized.y + 1.0);

            constexpr Color white{1.0, 1.0, 1.0};
            constexpr Color blue{0.5, 0.7, 1.0};

            return (1.0 - blendingFactor) * white + blendingFactor * blue;
        }

        /**
         * @brief Calculates local surface illumination.
         *
         * Combines ambient illumination, Lambertian diffuse lighting
         * and Phong specular highlights.
         *
         * Casts a shadow ray toward the directional light to determine
         * whether another object blocks direct illumination.
         *
         * Does not calculate recursive reflection or refraction.
         *
         * @param ray Incoming ray, used to determine the viewing direction.
         * @param record Intersection information.
         * @param scene Scene used for shadow intersection queries.
         * @return Locally shaded surface color.
         *
         * @note Lighting is currently hardcoded and will be replaced
         *       by the scene's configurable lighting properties.
         */
        Color calculateLocalLighting(const Ray& ray, const HitRecord& record, const Scene& scene) {
            constexpr double ambient = 0.15;
            static const vec3 lightDirection = vec3{-1, 1, 1}.normalized();

            const Color& baseColor = record.material.getAlbedo();

            // Lambertian diffuse lighting.
            const double normalAlignment = record.normal.dot(lightDirection);
            double diffuseIntensity = std::max(0.0, normalAlignment);

            // Check whether geometry blocks the directional light.
            const Ray shadowRay{record.point, lightDirection};

            const bool inShadow = scene.getWorld().hit(
                shadowRay, 0.001, std::numeric_limits<double>::infinity()
            ).has_value();

            if (inShadow) {
                diffuseIntensity = 0.0;
            }

            double specularIntensity = 0.0;

            // Phong highlights require direct illumination.
            if (!inShadow && diffuseIntensity > 0.0) {
                const vec3 viewDirection = -ray.getDirection().normalized();
                const vec3 reflectedLight = (-lightDirection).reflect(record.normal);

                specularIntensity = record.material.getSpecularStrength() *
                    std::pow(
                        std::max(0.0, reflectedLight.dot(viewDirection)),
                        record.material.getShininess()
                    );
            }

            // Ambient illumination remains present even in shadow.
            const double finalIntensity = ambient + (1.0 - ambient) * diffuseIntensity;

            return finalIntensity * baseColor + specularIntensity * Color{1.0, 1.0, 1.0};
        }

        /**
         * @brief Calculates the color visible in the reflected direction.
         *
         * Reflects the incoming ray around the surface normal and
         * recursively traces the resulting secondary ray.
         *
         * @param ray Incoming ray.
         * @param record Surface intersection information.
         * @param scene Scene to trace the reflected ray through.
         * @param depth Remaining recursion depth before reflection.
         * @return Reflected color before applying material reflectivity.
         */
        Color calculateReflection(const Ray& ray, const HitRecord& record, const Scene& scene, int depth) {
            const vec3 reflectedDirection =
                ray.getDirection().normalized().reflect(record.normal);

            const Ray reflectedRay{record.point, reflectedDirection};

            return rayColor(reflectedRay, scene, depth - 1);
        }

        /**
         * @brief Calculates the color transmitted through a surface.
         *
         * Determines the refractive index ratio according to whether
         * the ray is entering or exiting the material.
         *
         * Uses Snell's law to calculate the transmitted direction.
         * Falls back to reflection when total internal reflection occurs.
         *
         * @param ray Incoming ray.
         * @param record Surface intersection information.
         * @param scene Scene to trace the transmitted ray through.
         * @param depth Remaining recursion depth before refraction.
         * @return Transmitted color before applying material transparency.
         *
         * @note Assumes the surrounding medium is air.
         */
        Color calculateRefraction(const Ray& ray, const HitRecord& record, const Scene& scene, int depth) {
            // Entering: air to material. Exiting: material to air.
            const double eta = record.frontFace
                ? 1.0 / record.material.getRefractiveIndex()
                : record.material.getRefractiveIndex();

            const vec3 incomingDirection = ray.getDirection().normalized();
            const auto refractedDirection = incomingDirection.refract(record.normal, eta);

            // Total internal reflection prevents transmission.
            if (!refractedDirection) {
                return calculateReflection(ray, record, scene, depth);
            }

            const Ray refractedRay{record.point, *refractedDirection};

            return rayColor(refractedRay, scene, depth - 1);
        }

        /**
         * @brief Calculates the final color of a single image pixel.
         *
         * Divides the pixel into a deterministic square sampling grid,
         * traces a primary ray through each subdivision's center,
         * and averages the resulting colors.
         *
         * @param camera Camera used for ray generation.
         * @param scene Scene to render.
         * @param x Horizontal pixel index.
         * @param y Vertical pixel index.
         * @param settings Validated rendering configuration.
         *
         * @return Average color of all subpixel samples.
         *
         * @pre Rendering settings have already been validated.
         */
        Color samplePixel(const Camera& camera, const Scene& scene, std::size_t x, std::size_t y, const RenderSettings& settings) {
            Color accumulator{0, 0, 0};

            // Generate one ray through each sampling region's center.
            for (std::size_t sy = 0; sy < settings.samplesPerAxis; ++sy) {
                const double offsetY = (sy + 0.5) / settings.samplesPerAxis;

                for (std::size_t sx = 0; sx < settings.samplesPerAxis; ++sx) {
                    const double offsetX = (sx + 0.5) / settings.samplesPerAxis;

                    const Ray ray = camera.getRay(x, y, offsetX, offsetY);

                    accumulator += rayColor(ray, scene, settings.maxDepth);
                }
            }

            // Use floating-point multiplication to avoid integer overflow.
            const double totalSamples =
                static_cast<double>(settings.samplesPerAxis) * settings.samplesPerAxis;

            return accumulator / totalSamples;
        }
    }

    Color rayColor(const Ray& ray, const Scene& scene, int depth) {
        // Terminate recursive ray tracing when the budget is exhausted.
        if (depth <= 0) {
            return Color{0, 0, 0};
        }

        // Ignore intersections extremely close to the ray's origin
        // to reduce numerical self-intersection artifacts.
        const auto record = scene.getWorld().hit(
            ray, 0.001, std::numeric_limits<double>::infinity()
        );

        if (!record) {
            return calculateBackground(ray);
        }

        const Color localColor = calculateLocalLighting(ray, *record, scene);

        const double reflectivity = record->material.getReflectivity();
        const double transparency = record->material.getTransparency();

        // Trace secondary rays only when they contribute to the result.
        const Color reflectedColor = reflectivity > 0.0
            ? calculateReflection(ray, *record, scene, depth)
            : Color{};

        const Color refractedColor = transparency > 0.0
            ? calculateRefraction(ray, *record, scene, depth)
            : Color{};

        // Blend local illumination, reflection and refraction
        // using the material's contribution coefficients.
        return (1.0 - reflectivity - transparency) * localColor
            + reflectivity * reflectedColor
            + transparency * refractedColor;
    }

    void render(Image& image, const Camera& camera, const Scene& scene, const RenderSettings& settings) {
        // Validate configuration once at the public API boundary.
        settings.validate();

        // Traverse the image in row-major order.
        for (std::size_t y = 0; y < image.getHeight(); ++y) {
            for (std::size_t x = 0; x < image.getWidth(); ++x) {
                const Color pixelColor = samplePixel(camera, scene, x, y, settings);
                image.setPixel(x, y, pixelColor);
            }
        }
    }
}
//
// Created by Daniel on 07/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_MATERIAL_HPP
#define DISTRIBUTEDRAYTRACER_MATERIAL_HPP

#include "color.hpp"
#include <cmath>
#include <stdexcept>

namespace rt {

    /**
     * @brief Describes the optical properties of an object's surface.
     *
     * Stores the parameters required for ambient, diffuse and specular
     * lighting, as well as recursive reflection and refraction.
     *
     * All properties are validated during construction and exposed
     * through read-only getters to preserve the class invariants.
     *
     * Reflectivity and transparency must sum to at most 1.
     */
    class Material {
    private:
        Color albedo;
        double specularStrength;
        double shininess;
        double reflectivity;
        double transparency;
        double refractiveIndex;

        /**
         * @brief Validates all material properties.
         *
         * Ensures that:
         * - All numerical values are finite.
         * - Albedo components are within [0, 1].
         * - Specular strength is within [0, 1].
         * - Shininess is positive.
         * - Reflectivity and transparency are within [0, 1].
         * - Refractive index is positive.
         * - Reflectivity and transparency sum to at most 1.
         *
         * @throws std::invalid_argument If any invariant is violated.
         */
        void validate() const {
            if (!std::isfinite(specularStrength) ||
                !std::isfinite(shininess) ||
                !std::isfinite(reflectivity) ||
                !std::isfinite(transparency) ||
                !std::isfinite(refractiveIndex)) {
                throw std::invalid_argument("All values must be finite");
            }

            if (!(0.0 <= albedo.x && albedo.x <= 1.0) ||
                !(0.0 <= albedo.y && albedo.y <= 1.0) ||
                !(0.0 <= albedo.z && albedo.z <= 1.0)) {
                throw std::invalid_argument("Material albedo is out of bounds");
            }

            if (specularStrength < 0 || specularStrength > 1) {
                throw std::invalid_argument("Material specularStrength is out of bounds");
            }

            if (shininess <= 0) {
                throw std::invalid_argument("Material shininess must be greater than zero");
            }

            if (reflectivity < 0 || reflectivity > 1) {
                throw std::invalid_argument("Material reflectivity is out of bounds");
            }

            if (transparency < 0 || transparency > 1) {
                throw std::invalid_argument("Material transparency is out of bounds");
            }

            if (refractiveIndex <= 0) {
                throw std::invalid_argument("Material refractiveIndex is out of bounds");
            }

            if (reflectivity + transparency > 1) {
                throw std::invalid_argument("Reflectivity plus transparency must not exceed 1");
            }
        }

    public:
        /**
         * @brief Constructs a material with the specified optical properties.
         *
         * @param albedo Base RGB surface color.
         * @param specularStrength Brightness of specular highlights.
         * @param shininess Exponent controlling specular highlight sharpness.
         * @param reflectivity Weight of the recursively reflected color.
         * @param transparency Weight of the transmitted color.
         * @param refractiveIndex Refractive index of the material.
         *
         * @throws std::invalid_argument If any property is invalid.
         */
        Material(const Color& albedo = Color{}, const double specularStrength = 0.5, const double shininess = 32.0,
            const double reflectivity = 0.0, const double transparency = 0.0, const double refractiveIndex = 1.5)
            : albedo(albedo),
              specularStrength(specularStrength),
              shininess(shininess),
              reflectivity(reflectivity),
              transparency(transparency),
              refractiveIndex(refractiveIndex) {
            validate();
        }

        /** @brief Returns the base RGB surface color. */
        [[nodiscard]] constexpr const Color& getAlbedo() const noexcept {
            return albedo;
        }

        /** @brief Returns the strength of specular highlights. */
        [[nodiscard]] constexpr double getSpecularStrength() const noexcept {
            return specularStrength;
        }

        /** @brief Returns the exponent controlling highlight sharpness. */
        [[nodiscard]] constexpr double getShininess() const noexcept {
            return shininess;
        }

        /** @brief Returns the reflected color contribution coefficient. */
        [[nodiscard]] constexpr double getReflectivity() const noexcept {
            return reflectivity;
        }

        /** @brief Returns the transmitted color contribution coefficient. */
        [[nodiscard]] constexpr double getTransparency() const noexcept {
            return transparency;
        }

        /** @brief Returns the material's refractive index. */
        [[nodiscard]] constexpr double getRefractiveIndex() const noexcept {
            return refractiveIndex;
        }
    };
}

#endif // DISTRIBUTEDRAYTRACER_MATERIAL_HPP
//
// Created by Daniel on 27/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_DIRECTIONAL_LIGHT_HPP
#define DISTRIBUTEDRAYTRACER_DIRECTIONAL_LIGHT_HPP

#include "vec3.hpp"
#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace rt {

    /**
     * @brief Represents a directional light source.
     *
     * Models an infinitely distant light source whose rays are parallel
     * throughout the scene.
     *
     * Stores a normalized direction pointing toward the light source
     * and a non-negative, finite light intensity.
     *
     * Unlike a positional light, a directional light has no position
     * or distance-based attenuation.
     */
    class DirectionalLight {
    private:
        vec3 direction;
        double intensity;

        /**
         * @brief Validates the light intensity.
         *
         * @param intensity Intensity to validate.
         * @return The validated intensity.
         *
         * @throws std::invalid_argument If the intensity is negative
         *         or non-finite.
         */
        static double validateIntensity(const double intensity) {
            if (intensity < 0.0 || !std::isfinite(intensity)) {
                throw std::invalid_argument("Intensity must be non-negative and finite");
            }

            return intensity;
        }

        /**
         * @brief Validates and normalizes the light direction.
         *
         * Scales the vector by its largest absolute component before
         * normalization to avoid overflow and underflow when
         * calculating the vector length.
         *
         * @param direction Direction pointing toward the light source.
         * @return The normalized light direction.
         *
         * @throws std::invalid_argument If the direction is zero
         *         or contains non-finite components.
         */
        static vec3 validateDirection(const vec3& direction) {
            if (!std::isfinite(direction.x) ||
                !std::isfinite(direction.y) ||
                !std::isfinite(direction.z)) {
                throw std::invalid_argument("Direction must be finite");
            }

            if (direction.x == 0 && direction.y == 0 && direction.z == 0) {
                throw std::invalid_argument("Direction cant be the zero vector");
            }

            // Rescale the vector before calculating its length.
            const double scale = std::max({
                std::abs(direction.x),
                std::abs(direction.y),
                std::abs(direction.z)
            });

            const vec3 newDirection = direction / scale;

            return newDirection.normalized();
        }

    public:
        /**
         * @brief Constructs a directional light.
         *
         * @param direction Direction pointing toward the light source.
         *                  Does not need to be normalized.
         * @param intensity Strength of the light. Defaults to 1.0.
         *                  Zero represents a disabled light.
         *
         * @throws std::invalid_argument If either argument is invalid.
         */
        explicit DirectionalLight(const vec3& direction, const double intensity = 1)
            : direction(validateDirection(direction)), intensity(validateIntensity(intensity)) {}

        /** @brief Returns the normalized direction toward the light source. */
        [[nodiscard]] constexpr vec3 getDirection() const noexcept {
            return direction;
        }

        /** @brief Returns the light intensity. */
        [[nodiscard]] constexpr double getIntensity() const noexcept {
            return intensity;
        }
    };
}

#endif // DISTRIBUTEDRAYTRACER_DIRECTIONAL_LIGHT_HPP
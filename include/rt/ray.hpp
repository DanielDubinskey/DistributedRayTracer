//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_RAY_H
#define DISTRIBUTEDRAYTRACER_RAY_H

#include "rt/vec3.hpp"

namespace rt {

    /**
     * @brief Represents a parametric ray in three-dimensional space.
     *
     * A ray is defined by an origin and a direction using:
     * P(t) = origin + t * direction.
     *
     * Used for primary, shadow, reflected and refracted rays.
     * The direction is stored as supplied and is not normalized
     * automatically.
     */
    class Ray {
    private:
        vec3 origin;
        vec3 direction;

    public:
        /**
         * @brief Constructs a ray from an origin and a direction.
         * @param origin Starting position of the ray.
         * @param direction Direction vector of the ray.
         */
        constexpr Ray(const vec3& origin, const vec3& direction) noexcept
            : origin(origin), direction(direction) {}

        /** @brief Returns the ray's starting position. */
        [[nodiscard]] constexpr const vec3& getOrigin() const noexcept {
            return origin;
        }

        /** @brief Returns the ray's direction vector. */
        [[nodiscard]] constexpr const vec3& getDirection() const noexcept {
            return direction;
        }

        /**
         * @brief Calculates a point along the ray's supporting line.
         *
         * Positive t values move along the ray's direction,
         * while negative values move in the opposite direction.
         *
         * @param t Parametric position along the line.
         * @return The calculated three-dimensional point.
         *
         * @note t represents signed distance only when the
         *       direction has unit length.
         */
        [[nodiscard]] constexpr vec3 at(const double t) const noexcept {
            return origin + direction * t;
        }
    };
}

#endif // DISTRIBUTEDRAYTRACER_RAY_H
//
// Created by Daniel on 06/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_HITTABLE_HPP
#define DISTRIBUTEDRAYTRACER_HITTABLE_HPP

#include <optional>

#include "hit_record.hpp"
#include "ray.hpp"

namespace rt {

    /**
     * @brief Abstract interface for objects that support ray intersections.
     *
     * Allows the renderer to work with different geometric shapes,
     * object collections and acceleration structures without depending
     * on their concrete implementations.
     *
     * Derived classes are responsible for implementing their own
     * intersection algorithms.
     */
    class Hittable {
    public:
        /**
         * @brief Virtual destructor supporting safe polymorphic destruction.
         */
        virtual ~Hittable() = default;

        /**
         * @brief Finds the closest valid intersection with a ray.
         *
         * Only intersections satisfying tMin < t < tMax are accepted.
         *
         * @param ray Ray to test for intersection.
         * @param tMin Exclusive lower intersection boundary.
         * @param tMax Exclusive upper intersection boundary.
         *
         * @return The closest valid intersection record, or std::nullopt
         *         if no valid intersection exists.
         *
         * @note Intersection queries must not propagate exceptions.
         */
        [[nodiscard]] virtual std::optional<HitRecord> hit(const Ray& ray, double tMin, double tMax) const noexcept = 0;
    };
}

#endif // DISTRIBUTEDRAYTRACER_HITTABLE_HPP
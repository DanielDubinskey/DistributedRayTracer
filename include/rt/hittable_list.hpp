//
// Created by Daniel on 06/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_HITTABLE_LIST_HPP
#define DISTRIBUTEDRAYTRACER_HITTABLE_LIST_HPP

#include <memory>
#include <vector>
#include <stdexcept>
#include <utility>
#include <optional>

#include "hittable.hpp"

namespace rt {

    /**
     * @brief An owning collection of intersectable objects.
     *
     * Implements the Hittable interface, allowing multiple geometric
     * objects to be treated as a single intersectable entity.
     *
     * Objects are exclusively owned through std::unique_ptr.
     *
     * Uses linear traversal to find the closest valid intersection.
     */
    class HittableList : public Hittable {
    private:
        std::vector<std::unique_ptr<Hittable>> objects;

    public:
        /**
         * @brief Adds an object and transfers its ownership to the list.
         *
         * @param object Unique pointer to the object being added.
         *
         * @throws std::invalid_argument If the supplied pointer is null.
         * @throws std::bad_alloc If memory allocation fails.
         */
        void add(std::unique_ptr<Hittable> object) {
            if (object == nullptr) {
                throw std::invalid_argument("null object");
            }

            objects.push_back(std::move(object));
        }

        /**
         * @brief Removes and destroys all owned objects.
         */
        void clear() noexcept {
            objects.clear();
        }

        /**
         * @brief Finds the closest valid intersection among all objects.
         *
         * Iterates over the collection and progressively reduces
         * the upper intersection boundary whenever a closer hit
         * is discovered.
         *
         * @param ray Ray to test against the collection.
         * @param tMin Exclusive lower intersection boundary.
         * @param tMax Exclusive upper intersection boundary.
         *
         * @return The closest valid intersection record, or std::nullopt
         *         if no object intersects the ray within the interval.
         *
         * @note An empty collection always returns std::nullopt.
         * @note For equal intersection parameters, the first encountered
         *       valid intersection is retained.
         *
         * @complexity O(n), where n is the number of stored objects,
         *             assuming constant-time intersection queries per object.
         */
        [[nodiscard]] std::optional<HitRecord> hit(const Ray& ray, double tMin, double tMax) const noexcept override {
            std::optional<HitRecord> hitRecord;
            double closestSoFar = tMax;

            for (const auto& object : objects) {
                if (const auto candidate = object->hit(ray, tMin, closestSoFar)) {
                    hitRecord = *candidate;

                    // Exclude intersections farther than the current hit.
                    closestSoFar = candidate->t;
                }
            }

            return hitRecord;
        }
    };
}

#endif // DISTRIBUTEDRAYTRACER_HITTABLE_LIST_HPP
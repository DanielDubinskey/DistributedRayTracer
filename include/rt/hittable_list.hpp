//
// Created by Daniel on 06/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_HITTABLE_LIST_HPP
#define DISTRIBUTEDRAYTRACER_HITTABLE_LIST_HPP
#include <memory>
#include <vector>
#include <stdexcept>
#include <utility>
#include "hittable.hpp"

namespace rt {
    class HittableList : public Hittable {
    private:
        std::vector<std::unique_ptr<Hittable>> objects;
    public:
        void add(std::unique_ptr<Hittable> object) {
            if (object == nullptr) {
                throw std::invalid_argument("null object");
            }
            objects.push_back(std::move(object));
        }
        void clear() noexcept {
            objects.clear();
        }
        [[nodiscard]] std::optional<HitRecord> hit( const Ray& ray, double tMin, double tMax) const noexcept override {
            std::optional<HitRecord> hitRecord;
            double closestSoFar = tMax;
            for (const auto& object : objects) {
                if (const auto candidate = object->hit(ray, tMin, closestSoFar)) {
                    hitRecord = *candidate;
                    closestSoFar = candidate->t;
                }
            }

            return hitRecord;
        }
    };
}

#endif //DISTRIBUTEDRAYTRACER_HITTABLE_LIST_HPP

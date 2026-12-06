//
// Created by Daniel on 06/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_HITTABLE_HPP
#define DISTRIBUTEDRAYTRACER_HITTABLE_HPP
#include <optional>

#include "hit_record.hpp"
#include "ray.hpp"

namespace rt {
    class Hittable {
        public:
        virtual ~Hittable() = default;
        [[nodiscard]] virtual std::optional<HitRecord> hit(const Ray& ray,  double tMin, double tMax) const noexcept = 0;
    };
}

#endif //DISTRIBUTEDRAYTRACER_HITTABLE_HPP

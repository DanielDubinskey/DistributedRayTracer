//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_RAY_H
#define DISTRIBUTEDRAYTRACER_RAY_H
#include "rt/Vec3.hpp"

namespace rt {
    class Ray {
    private:
        Vec3 origin;
        Vec3 direction;

    public:
        constexpr Ray(const Vec3& origin, const Vec3& direction) noexcept: origin(origin), direction(direction){}
        [[nodiscard]] constexpr const Vec3& getOrigin() const noexcept {return origin;}
        [[nodiscard]] constexpr const Vec3& getDirection() const noexcept {return direction;}
        [[nodiscard]] constexpr Vec3 at(const double t) const noexcept {return origin + direction * t;}
    };
}

#endif //DISTRIBUTEDRAYTRACER_RAY_H

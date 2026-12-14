//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_RAY_H
#define DISTRIBUTEDRAYTRACER_RAY_H
#include "rt/vec3.hpp"

namespace rt {
    class Ray {
    private:
        vec3 origin;
        vec3 direction;

    public:
        constexpr Ray(const vec3& origin, const vec3& direction) noexcept: origin(origin), direction(direction){}
        [[nodiscard]] constexpr const vec3& getOrigin() const noexcept {return origin;}
        [[nodiscard]] constexpr const vec3& getDirection() const noexcept {return direction;}
        [[nodiscard]] constexpr vec3 at(const double t) const noexcept {return origin + direction * t;}
    };
}

#endif //DISTRIBUTEDRAYTRACER_RAY_H

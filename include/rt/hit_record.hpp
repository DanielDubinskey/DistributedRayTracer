//
// Created by Daniel on 06/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_HIT_RECORD_HPP
#define DISTRIBUTEDRAYTRACER_HIT_RECORD_HPP
#include "material.hpp"
#include "vec3.hpp"

namespace rt {
    struct HitRecord {
        double t{};
        vec3 point;
        vec3 normal;
        Material material;
        bool frontFace = false;
    };
}

#endif //DISTRIBUTEDRAYTRACER_HIT_RECORD_HPP

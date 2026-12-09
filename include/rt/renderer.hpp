//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_RENDERER_HPP
#define DISTRIBUTEDRAYTRACER_RENDERER_HPP
#include "color.hpp"
#include "ray.hpp"
#include "sphere.hpp"


namespace rt {
    [[nodiscard]] Color rayColor(const Ray& ray, const Hittable& object, int depth=10);
}


#endif //DISTRIBUTEDRAYTRACER_RENDERER_HPP

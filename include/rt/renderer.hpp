//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_RENDERER_HPP
#define DISTRIBUTEDRAYTRACER_RENDERER_HPP
#include "camera.hpp"
#include "color.hpp"
#include "image.hpp"
#include "ray.hpp"
#include "sphere.hpp"


namespace rt {
    [[nodiscard]] Color rayColor(const Ray& ray, const Hittable& object, int depth=10);
    void render(Image& image, const Camera& camera, const Hittable& world, std::size_t samplesPerAxis = 1, int depth=5);
}


#endif //DISTRIBUTEDRAYTRACER_RENDERER_HPP

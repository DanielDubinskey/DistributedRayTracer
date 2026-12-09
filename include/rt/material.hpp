//
// Created by Daniel on 07/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_MATERIAL_HPP
#define DISTRIBUTEDRAYTRACER_MATERIAL_HPP
#include "color.hpp"

namespace rt {
    struct Material {
        Color albedo;
        double specularStrength = 0.5;
        double shininess = 32.0;
        double reflectivity = 0.0;
        double transparency = 0.0;
        double refractiveIndex = 1.5;
    };
}

#endif //DISTRIBUTEDRAYTRACER_MATERIAL_HPP

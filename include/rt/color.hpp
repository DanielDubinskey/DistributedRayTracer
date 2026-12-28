//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_COLOR_H
#define DISTRIBUTEDRAYTRACER_COLOR_H

#include "rt/vec3.hpp"

namespace rt {

    /**
     * @brief Represents an RGB color using three floating-point components.
     *
     * The x, y and z components correspond to red, green and blue.
     *
     * Reuses vec3 arithmetic for color blending, lighting calculations
     * and sample accumulation.
     *
     * Color components may exceed the range [0, 1] during rendering.
     * Values are clamped when exporting the final image.
     */
    using Color = vec3;
}

#endif // DISTRIBUTEDRAYTRACER_COLOR_H
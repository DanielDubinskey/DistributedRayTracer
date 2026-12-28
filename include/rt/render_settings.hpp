//
// Created by Daniel on 27/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_RENDER_SETTINGS_HPP
#define DISTRIBUTEDRAYTRACER_RENDER_SETTINGS_HPP

#include <cstddef>
#include <stdexcept>

namespace rt {

    /**
     * @brief Configuration parameters for the rendering process.
     *
     * Controls sampling quality and recursive ray tracing depth
     * independently of scene geometry and camera configuration.
     *
     * Properties are publicly configurable and must be validated
     * before rendering begins.
     */
    struct RenderSettings {

        /**
         * @brief Number of subpixel samples along each pixel axis.
         *
         * The total number of primary rays per pixel is the square
         * of this value.
         *
         * A value of 1 disables supersampling.
         */
        std::size_t samplesPerAxis = 1;

        /**
         * @brief Initial recursion depth budget for ray tracing.
         *
         * Each recursive reflection or refraction decreases the
         * remaining depth by one.
         *
         * Recursive ray tracing terminates when the remaining
         * depth reaches zero.
         */
        int maxDepth = 5;

        /**
         * @brief Validates the rendering configuration.
         *
         * @throws std::invalid_argument If either the sampling count
         *         or recursion depth is non-positive.
         */
        void validate() const {
            if (maxDepth <= 0 || samplesPerAxis == 0) {
                throw std::invalid_argument("Render settings must be greater than 0.");
            }
        }
    };
}

#endif // DISTRIBUTEDRAYTRACER_RENDER_SETTINGS_HPP
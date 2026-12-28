//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_RENDERER_HPP
#define DISTRIBUTEDRAYTRACER_RENDERER_HPP

#include "camera.hpp"
#include "color.hpp"
#include "image.hpp"
#include "ray.hpp"
#include "render_settings.hpp"
#include "scene.hpp"

namespace rt {

    /**
     * @brief Calculates the color visible along a ray.
     *
     * Finds the closest scene intersection and combines local
     * lighting with recursive reflection and refraction.
     *
     * Returns the background color if no intersection occurs,
     * or black if the recursion budget is exhausted.
     *
     * @param ray Ray to trace.
     * @param scene Scene containing geometry and lighting configuration.
     * @param depth Remaining recursion depth.
     *
     * @return Calculated RGB color.
     *
     * @pre The ray direction must be suitable for normalization.
     * @note Returned color components are not clamped to [0, 1].
     */
    [[nodiscard]] Color rayColor(const Ray& ray, const Scene& scene, int depth = 10);

    /**
     * @brief Renders a complete image of the supplied scene.
     *
     * Generates primary rays using the camera, calculates pixel colors
     * through deterministic supersampling and stores the results
     * in the supplied image.
     *
     * @param image Destination image.
     * @param camera Camera used to generate primary rays.
     * @param scene Scene to render.
     * @param settings Sampling and recursion configuration.
     *
     * @pre Camera and image dimensions must match.
     * @pre Scene geometry and configuration must remain unchanged
     *      throughout rendering.
     *
     * @throws std::invalid_argument If the rendering settings are invalid.
     */
    void render(Image& image, const Camera& camera, const Scene& scene, const RenderSettings& settings = RenderSettings{});
}

#endif // DISTRIBUTEDRAYTRACER_RENDERER_HPP
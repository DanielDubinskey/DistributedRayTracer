//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_CAMERA_HPP
#define DISTRIBUTEDRAYTRACER_CAMERA_HPP

#include <cstddef>
#include <stdexcept>

#include "rt/ray.hpp"
#include "rt/vec3.hpp"

namespace rt {

    /**
     * @brief A fixed perspective camera that generates primary rays.
     *
     * Converts two-dimensional pixel coordinates into rays passing
     * through a rectangular viewport in three-dimensional space.
     *
     * The camera is positioned at the origin and faces the negative
     * Z-axis, with a vertical field of view of 90 degrees.
     *
     * Supports subpixel sampling for anti-aliasing.
     */
    class Camera {
    private:
        vec3 origin;

        std::size_t imageWidth;
        std::size_t imageHeight;

        double focalLength;
        double viewportHeight;
        double viewportWidth;

        /**
         * @brief Calculates the viewport width using the image aspect ratio.
         *
         * Preserves the proportions of rendered objects by matching
         * the viewport aspect ratio to the image aspect ratio.
         *
         * @throws std::invalid_argument If either dimension is zero.
         */
        constexpr double calculateViewportWidth(const std::size_t width, const std::size_t height) const {
            if (width == 0 || height == 0) {
                throw std::invalid_argument("The width and height must be non-zero.");
            }

            const double aspectRatio = static_cast<double>(width) / static_cast<double>(height);
            return viewportHeight * aspectRatio;
        }

    public:
        /**
         * @brief Constructs a camera for the specified image resolution.
         *
         * @param imageWidth Image width in pixels.
         * @param imageHeight Image height in pixels.
         *
         * @throws std::invalid_argument If either dimension is zero.
         */
        constexpr Camera(const std::size_t imageWidth, const std::size_t imageHeight)
            : origin(0, 0, 0),
              imageWidth(imageWidth),
              imageHeight(imageHeight),
              focalLength(1.0),
              viewportHeight(2.0),
              viewportWidth(calculateViewportWidth(imageWidth, imageHeight)) {}

        /**
         * @brief Generates a camera ray through a sampling position within a pixel.
         *
         * Pixel coordinates start in the top-left corner of the image.
         * The default offsets generate a ray through the pixel center.
         *
         * @param x Horizontal pixel index.
         * @param y Vertical pixel index.
         * @param offsetX Horizontal subpixel offset in [0, 1).
         * @param offsetY Vertical subpixel offset in [0, 1).
         *
         * @return A ray from the camera origin through the viewport sample.
         *
         * @throws std::out_of_range If the pixel coordinates or offsets
         *         are invalid.
         *
         * @note The returned ray direction is not normalized.
         */
        [[nodiscard]] constexpr Ray getRay(const std::size_t x, const std::size_t y, const double offsetX = 0.5, const double offsetY = 0.5) const {
            if (x >= imageWidth || y >= imageHeight) {
                throw std::out_of_range("x >= imageWidth or y >= imageHeight");
            }

            if (!(0 <= offsetX && offsetX < 1) || !(0 <= offsetY && offsetY < 1)) {
                throw std::out_of_range("offset must be in the range [0,1)");
            }

            // Pixel dimensions in world coordinates.
            const double deltaX = viewportWidth / static_cast<double>(imageWidth);
            const double deltaY = viewportHeight / static_cast<double>(imageHeight);

            // Convert image coordinates into viewport coordinates.
            // Image Y increases downward, while world Y increases upward.
            const double Px = -viewportWidth / 2 + (x + offsetX) * deltaX;
            const double Py = viewportHeight / 2 - (y + offsetY) * deltaY;
            const double Pz = -focalLength;

            const vec3 pixelPos(Px, Py, Pz);
            const vec3 rayDir(pixelPos - origin);

            return Ray(origin, rayDir);
        }
    };
}

#endif // DISTRIBUTEDRAYTRACER_CAMERA_HPP
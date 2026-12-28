//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_IMAGE_H
#define DISTRIBUTEDRAYTRACER_IMAGE_H

#include <cstddef>
#include <vector>
#include <stdexcept>
#include <limits>

#include "color.hpp"

namespace rt {

    /**
     * @brief Represents a two-dimensional RGB image stored in memory.
     *
     * Pixels are stored in a contiguous, one-dimensional buffer
     * using row-major ordering.
     *
     * Image coordinates start at the top-left corner.
     *
     * Responsible for pixel storage and access, independently
     * of rendering and file serialization.
     */
    class Image {
    private:
        std::size_t width;
        std::size_t height;

        std::vector<Color> pixels;

        /**
         * @brief Validates image dimensions and calculates the pixel count.
         *
         * Checks for integer overflow before multiplying the dimensions.
         *
         * @throws std::invalid_argument If either dimension is zero.
         * @throws std::overflow_error If the pixel count exceeds
         *         the maximum representable std::size_t value.
         */
        static std::size_t calculatePixelCount(const std::size_t width, const std::size_t height) {
            if (width == 0 || height == 0) {
                throw std::invalid_argument("Invalid image dimensions");
            }

            if (width > std::numeric_limits<std::size_t>::max() / height) {
                throw std::overflow_error("Image dimensions overflow");
            }

            return width * height;
        }

        /**
         * @brief Converts two-dimensional coordinates into a linear index.
         *
         * Uses row-major ordering: index = y * width + x.
         *
         * @throws std::out_of_range If either coordinate is invalid.
         */
        [[nodiscard]] std::size_t getPixelIndex(const std::size_t x, const std::size_t y) const {
            if (x >= width || y >= height) {
                throw std::out_of_range("Invalid pixel coordinates");
            }

            return y * width + x;
        }

    public:
        /**
         * @brief Constructs an image with the specified dimensions.
         *
         * Allocates the pixel buffer and initializes all pixels to black.
         *
         * @param width Image width in pixels.
         * @param height Image height in pixels.
         *
         * @throws std::invalid_argument If either dimension is zero.
         * @throws std::overflow_error If the pixel count overflows.
         * @throws std::length_error If the buffer exceeds the vector's limits.
         * @throws std::bad_alloc If memory allocation fails.
         */
        Image(const std::size_t width, const std::size_t height)
            : width(width), height(height), pixels(calculatePixelCount(width, height)) {}

        /** @brief Returns the image width in pixels. */
        [[nodiscard]] std::size_t getWidth() const noexcept {
            return width;
        }

        /** @brief Returns the image height in pixels. */
        [[nodiscard]] std::size_t getHeight() const noexcept {
            return height;
        }

        /**
         * @brief Replaces the color of a specified pixel.
         *
         * @param x Horizontal pixel index.
         * @param y Vertical pixel index.
         * @param color New pixel color.
         *
         * @throws std::out_of_range If the coordinates are invalid.
         */
        void setPixel(const std::size_t x, std::size_t y, const Color& color) {
            const std::size_t index = getPixelIndex(x, y);
            pixels[index] = color;
        }

        /**
         * @brief Retrieves the color of a specified pixel.
         *
         * @param x Horizontal pixel index.
         * @param y Vertical pixel index.
         *
         * @return A read-only reference to the stored pixel color.
         * @throws std::out_of_range If the coordinates are invalid.
         *
         * @note The reference must not be used after the underlying
         *       pixel storage has been destroyed or invalidated.
         */
        [[nodiscard]] const Color& getPixel(std::size_t x, std::size_t y) const {
            const std::size_t index = getPixelIndex(x, y);
            return pixels[index];
        }
    };
}

#endif // DISTRIBUTEDRAYTRACER_IMAGE_H
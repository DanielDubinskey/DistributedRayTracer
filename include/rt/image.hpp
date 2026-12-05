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
    class Image {
    private:
        std::size_t width;
        std::size_t height;
        std::vector<Color> pixels;
        static std::size_t calculatePixelCount(std::size_t width, std::size_t height) {
            if (width == 0 || height == 0) {
                throw std::invalid_argument("Invalid image dimensions");
            }

            if (width > std::numeric_limits<std::size_t>::max() / height) {
                throw std::overflow_error("Image dimensions overflow");
            }
            return width * height;
        }
        [[nodiscard]] std::size_t getPixelIndex(const std::size_t x,const std::size_t y) const {
            if (x >= width || y >= height) {
                throw std::out_of_range("Invalid pixel coordinates");
            }
            return y * width + x;
        }
    public:
        Image(const std::size_t width, std::size_t height): width(width),height(height), pixels(calculatePixelCount(width, height)) {}
        [[nodiscard]] std::size_t getWidth() const noexcept { return width; }
        [[nodiscard]] std::size_t getHeight() const noexcept { return height; }
        void setPixel(std::size_t x, std::size_t y, const Color& color) {
            std::size_t index = getPixelIndex(x,y);
            pixels[index] = color;
        }
        [[nodiscard]] const Color& getPixel(std::size_t x, std::size_t y) const {
            std::size_t index = getPixelIndex(x,y);
            return pixels[index];
        }
    };


}

#endif //DISTRIBUTEDRAYTRACER_IMAGE_H

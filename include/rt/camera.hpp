//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_CAMERA_HPP
#define DISTRIBUTEDRAYTRACER_CAMERA_HPP
#include <cstddef>
#include <stdexcept>
#include "rt/ray.hpp"
#include "rt/Vec3.hpp"

namespace rt {
    class Camera {
    private:
        Vec3 origin;
        std::size_t imageWidth;
        std::size_t imageHeight;
        double focalLength;
        double viewportHeight;
        double viewportWidth;

        constexpr double calculateViewportWidth(std::size_t width, std::size_t height) const{
            if (width == 0 || height == 0) {
                throw std::invalid_argument("The width and height must be non-zero.");
            }
            double aspectRatio = static_cast<double>(width) / static_cast<double>(height);
            return viewportHeight * aspectRatio;
        }
    public:
        constexpr Camera(const std::size_t imageWidth, const std::size_t imageHeight): origin(0,0,0), imageWidth(imageWidth), imageHeight(imageHeight), focalLength(1.0), viewportHeight(2.0), viewportWidth(calculateViewportWidth(imageWidth, imageHeight)) {}

        [[nodiscard]] constexpr  Ray getRay(std::size_t x, std::size_t y,const double offsetX = 0.5,const double offsetY = 0.5) const {
            if (x >= imageWidth || y >= imageHeight) {
                throw std::out_of_range("x >= imageWidth or y >= imageHeight");
            }

            if (!(0<= offsetX && offsetX < 1) || !(0<= offsetY && offsetY < 1)) {
                throw std::out_of_range("offset must be in the range [0,1)");
            }

            const double deltaX = viewportWidth / static_cast<double>(imageWidth);
            const double deltaY = viewportHeight / static_cast<double>(imageHeight);

            const double Px = -viewportWidth/2 + (x+offsetX) * deltaX;
            const double Py = viewportHeight/2 - (y+offsetY) * deltaY;
            const double Pz = -focalLength;

            const Vec3 pixelPos(Px, Py, Pz);
            const Vec3 rayDir(pixelPos - origin);
            return Ray(origin, rayDir);
        }
    };
}

#endif //DISTRIBUTEDRAYTRACER_CAMERA_HPP

#include <iostream>

#include "rt/ppm_writer.hpp"

void generateGradient() {
    constexpr std::size_t width = 640;
    constexpr std::size_t height = 360;

    rt::Image image{width, height};

    for (std::size_t y = 0; y < height; ++y) {
        for (std::size_t x = 0; x < width; ++x) {
            const double r = static_cast<double>(x) / (width - 1);
            const double g = static_cast<double>(y) / (height - 1);
            const double b = 0.25;

            image.setPixel(x, y, {r, g, b});
        }
    }

    rt::writePPM(image, "gradient.ppm");

    std::cout << "[PASS] Gradient image generated\n";
}

int main() {
    generateGradient();
    return 0;
}
//
// Created by Daniel on 05/12/2026.
//

#include "rt/ppm_writer.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>

void rt::writePPM(const Image& image, const std::string& fileName) {
    std::ofstream out;
    out.open(fileName);
    if (!out.is_open()) {
        throw std::runtime_error("Unable to open file for writing");
    }
    out << "P3"<<"\n"<<image.getWidth() << " " << image.getHeight() << "\n" <<255 <<"\n";
    for (std::size_t y = 0; y < image.getHeight(); ++y) {
        for (std::size_t x = 0; x < image.getWidth(); ++x) {
            const Color& color = image.getPixel(x,y);
            const int r = static_cast<int>(std::round(std::clamp(color.x, 0.0, 1.0) * 255.0));
            const int g = static_cast<int>(std::round(std::clamp(color.y, 0.0, 1.0) * 255.0));
            const int b = static_cast<int>(std::round(std::clamp(color.z, 0.0, 1.0) * 255.0));
            out << r << " " << g << " " << b << "\n";
        }
    }

    out.close();
    if (!out) {
        throw std::runtime_error("Failed to write PPM file");
    }
}

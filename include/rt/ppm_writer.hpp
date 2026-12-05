//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_PPM_WRITER_H
#define DISTRIBUTEDRAYTRACER_PPM_WRITER_H
#include <iosfwd>

#include "image.hpp"

namespace rt {
    void writePPM(const Image& image, const std::string& fileName);
}

#endif //DISTRIBUTEDRAYTRACER_PPM_WRITER_H

//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_PPM_WRITER_H
#define DISTRIBUTEDRAYTRACER_PPM_WRITER_H

#include <string>
#include "image.hpp"

namespace rt {

    /**
     * @brief Exports an image to a plain-text PPM (P3) file.
     *
     * Converts floating-point RGB channels into integers
     * in the range [0, 255].
     *
     * @param image The image to export.
     * @param fileName The destination file path.
     *
     * @pre All color components must be finite.
     * @throws std::runtime_error If opening or writing the file fails.
     *
     * @note Overwrites the destination file if it already exists.
     */
    void writePPM(const Image& image, const std::string& fileName);
}

#endif //DISTRIBUTEDRAYTRACER_PPM_WRITER_H
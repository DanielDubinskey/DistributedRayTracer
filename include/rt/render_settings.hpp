//
// Created by Daniel on 27/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_RENDER_SETTINGS_HPP
#define DISTRIBUTEDRAYTRACER_RENDER_SETTINGS_HPP
#include <cstddef>
#include <stdexcept>

namespace rt {
    struct RenderSettings {
        std::size_t samplesPerAxis = 1;
        int maxDepth = 5;
        void validate() const {
            if (maxDepth <= 0 || samplesPerAxis == 0) {
                throw std::invalid_argument("Render settings must be greater than 0.");
            }
        }
    };
}


#endif //DISTRIBUTEDRAYTRACER_RENDER_SETTINGS_HPP

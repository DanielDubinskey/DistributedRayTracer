//
// Created by Daniel on 07/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_MATERIAL_HPP
#define DISTRIBUTEDRAYTRACER_MATERIAL_HPP
#include "color.hpp"
#include <cmath>
#include <stdexcept>

namespace rt {
    class Material {
    private:
        Color albedo;
        double specularStrength;
        double shininess;
        double reflectivity;
        double transparency;
        double refractiveIndex;
        void validate() const {
            if (!std::isfinite(specularStrength) || !std::isfinite(shininess) || !std::isfinite(reflectivity) || !std::isfinite(transparency) ||
                !std::isfinite(refractiveIndex) ) {
                throw std::invalid_argument("All values must be finite");
            }
            if (!(0.0 <= albedo.x && albedo.x <= 1.0) ||
                !(0.0 <= albedo.y && albedo.y <= 1.0) ||
                !(0.0 <= albedo.z && albedo.z <= 1.0)) {
                throw std::invalid_argument("Material albedo is out of bounds");
            }

            if (specularStrength < 0 || specularStrength > 1) {
                throw std::invalid_argument("Material specularStrength is out of bounds");
            }

            if (shininess <= 0) {
                throw std::invalid_argument("Material shininess must be greater than zero");
            }
            if (reflectivity < 0 || reflectivity > 1) {
                throw std::invalid_argument("Material reflectivity is out of bounds");
            }
            if (transparency < 0 || transparency > 1) {
                throw std::invalid_argument("Material transparency is out of bounds");
            }
            if (refractiveIndex <= 0) {
                throw std::invalid_argument("Material refractiveIndex is out of bounds");
            }
            if (reflectivity + transparency > 1) {
                throw std::invalid_argument("Reflectivity plus transparency must not exceed 1");
            }
        }
    public:
        Material(const Color& albedo = Color{}, double specularStrength = 0.5, double shininess = 32.0,
            double reflectivity = 0.0, double transparency = 0.0, double refractiveIndex = 1.5) : albedo(albedo), specularStrength(specularStrength),
        shininess(shininess), reflectivity(reflectivity), transparency(transparency), refractiveIndex(refractiveIndex) {
            validate();
        }

        [[nodiscard]] constexpr const Color& getAlbedo() const noexcept {
            return albedo;
        }

        [[nodiscard]] constexpr double getSpecularStrength() const noexcept {
            return specularStrength;
        }

        [[nodiscard]] constexpr double getShininess() const noexcept {
            return shininess;
        }

        [[nodiscard]] constexpr double getReflectivity() const noexcept {
            return reflectivity;
        }

        [[nodiscard]] constexpr double getTransparency() const noexcept {
            return transparency;
        }

        [[nodiscard]] constexpr double getRefractiveIndex() const noexcept {
            return refractiveIndex;
        }
    };


}

#endif //DISTRIBUTEDRAYTRACER_MATERIAL_HPP

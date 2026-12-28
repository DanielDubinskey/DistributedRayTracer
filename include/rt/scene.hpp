//
// Created by Daniel on 27/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_SCENE_HPP
#define DISTRIBUTEDRAYTRACER_SCENE_HPP

#include <memory>
#include <utility>
#include <cmath>
#include <stdexcept>

#include "hittable_list.hpp"
#include "directional_light.hpp"

namespace rt {

    /**
     * @brief Represents a renderable three-dimensional scene.
     *
     * Manages geometric objects and lighting configuration independently
     * of the camera, rendering algorithm and output image.
     *
     * Owns geometric objects through HittableList and exposes their
     * intersection functionality through the Hittable interface.
     *
     * Currently supports a single directional light and a constant
     * ambient intensity.
     */
    class Scene {
    private:
        HittableList world;
        DirectionalLight light{{-1, 1, 1}, 1.0};
        double ambientIntensity = 0.15;

    public:
        /**
         * @brief Adds a geometric object to the scene.
         *
         * Transfers exclusive ownership to the underlying object collection.
         *
         * @param object Object to add to the scene.
         * @throws std::invalid_argument If the object pointer is null.
         * @throws std::bad_alloc If memory allocation fails.
         */
        void add(std::unique_ptr<Hittable> object) {
            world.add(std::move(object));
        }

        /**
         * @brief Removes and destroys all geometric objects in the scene.
         *
         * The lighting configuration remains unchanged.
         */
        void clear() noexcept {
            world.clear();
        }

        /**
         * @brief Provides read-only access to the scene's geometry.
         *
         * Exposes the abstract Hittable interface rather than the
         * concrete storage implementation.
         *
         * @return Reference to the scene's intersection interface.
         */
        [[nodiscard]] const Hittable& getWorld() const noexcept {
            return world;
        }

        /**
         * @brief Replaces the scene's directional light.
         *
         * @param newLight Validated directional light configuration.
         */
        void setLight(const DirectionalLight& newLight) noexcept {
            light = newLight;
        }

        /**
         * @brief Sets the scene's ambient lighting intensity.
         *
         * @param newIntensity Finite ambient intensity within [0, 1].
         * @throws std::invalid_argument If the intensity is invalid.
         */
        void setAmbientIntensity(const double newIntensity) {
            if (newIntensity < 0 || newIntensity > 1 || !std::isfinite(newIntensity)) {
                throw std::invalid_argument("Invalid ambient intensity");
            }

            ambientIntensity = newIntensity;
        }

        /** @brief Returns read-only access to the directional light. */
        [[nodiscard]] const DirectionalLight& getLight() const noexcept {
            return light;
        }

        /** @brief Returns the ambient lighting intensity. */
        [[nodiscard]] double getAmbientIntensity() const noexcept {
            return ambientIntensity;
        }
    };
}

#endif // DISTRIBUTEDRAYTRACER_SCENE_HPP
//
// Created by Daniel on 06/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_HIT_RECORD_HPP
#define DISTRIBUTEDRAYTRACER_HIT_RECORD_HPP

#include "material.hpp"
#include "vec3.hpp"

namespace rt {

    /**
     * @brief Stores information about a ray-object intersection.
     *
     * Provides the geometric and material information required
     * by the renderer to calculate lighting, reflection and refraction.
     *
     * Produced by geometric objects when a valid intersection occurs.
     * Typically returned inside std::optional to distinguish between
     * successful and unsuccessful intersections.
     */
    struct HitRecord {

        /**
         * @brief Intersection parameter along the ray.
         *
         * The intersection point is calculated using P(t) = O + tD.
         * Represents a physical distance only for a normalized ray
         * direction and non-negative t.
         */
        double t{};

        /** @brief Intersection position in world coordinates. */
        vec3 point;

        /**
         * @brief Unit surface normal oriented against the incoming ray.
         *
         * May be the outward normal or its negation, depending on
         * whether the ray is entering or exiting the object.
         */
        vec3 normal;

        /** @brief Optical properties of the intersected surface. */
        Material material;

        /**
         * @brief Indicates whether the ray hit the front-facing surface.
         *
         * True when the incoming ray direction has a negative dot
         * product with the outward normal; false otherwise.
         * Used to determine the refractive index ratio.
         */
        bool frontFace = false;
    };
}

#endif // DISTRIBUTEDRAYTRACER_HIT_RECORD_HPP
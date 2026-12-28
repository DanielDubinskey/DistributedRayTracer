//
// Created by Daniel on 06/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_SPHERE_HPP
#define DISTRIBUTEDRAYTRACER_SPHERE_HPP

#include <cmath>
#include <optional>
#include <stdexcept>

#include "vec3.hpp"
#include "hittable.hpp"
#include "hit_record.hpp"
#include "material.hpp"
#include "ray.hpp"

namespace rt {

    /**
     * @brief Represents a spherical geometric object.
     *
     * Defined by a center, a positive radius and a surface material.
     *
     * Implements the Hittable interface using an analytical
     * ray-sphere intersection algorithm based on a quadratic equation.
     */
    class Sphere : public Hittable {
    private:
        vec3 center;
        double radius;
        Material material;

        /**
         * @brief Validates the sphere's radius.
         *
         * @param radius Radius to validate.
         * @return The validated radius.
         *
         * @throws std::invalid_argument If the radius is non-positive
         *         or non-finite.
         */
        static double validateSphere(const double radius) {
            if (radius <= 0 || !std::isfinite(radius)) {
                throw std::invalid_argument("Radius must be positive and finite");
            }

            return radius;
        }

    public:
        /**
         * @brief Constructs a sphere with the specified geometry and material.
         *
         * @param center Center position in world coordinates.
         * @param radius Sphere radius in world units.
         * @param material Optical properties of the sphere's surface.
         *
         * @throws std::invalid_argument If the radius is invalid.
         */
        Sphere(const vec3& center, double radius, const Material& material = Material{Color{0.8, 0.2, 0.2}})
            : center(center), radius(validateSphere(radius)), material(material) {}

        /** @brief Returns the sphere's center in world coordinates. */
        [[nodiscard]] constexpr vec3 getCenter() const noexcept {
            return center;
        }

        /** @brief Returns the sphere's radius. */
        [[nodiscard]] constexpr double getRadius() const noexcept {
            return radius;
        }

        /**
         * @brief Calculates the closest valid ray-sphere intersection.
         *
         * Substitutes the parametric ray equation into the sphere
         * equation and solves the resulting quadratic equation.
         *
         * Accepts non-normalized ray directions.
         *
         * @param ray Ray to test for intersection.
         * @param tMin Exclusive lower intersection boundary.
         * @param tMax Exclusive upper intersection boundary.
         *
         * @return A HitRecord containing the closest valid intersection,
         *         or std::nullopt if no valid intersection exists.
         */
        [[nodiscard]] std::optional<HitRecord> hit(const Ray& ray, const double tMin, const double tMax) const noexcept override {
            // Vector from the sphere center to the ray origin.
            const vec3 oc = ray.getOrigin() - center;

            // Coefficients of the quadratic equation: at² + bt + c = 0.
            const double a = ray.getDirection().lengthSquared();
            const double b = 2.0 * oc.dot(ray.getDirection());
            const double c = oc.lengthSquared() - radius * radius;

            // A negative discriminant indicates no real intersection.
            // A zero value of a indicates a degenerate ray direction.
            const double discriminant = b * b - 4 * a * c;

            if (discriminant < 0 || a == 0) {
                return std::nullopt;
            }

            const double sqrtD = std::sqrt(discriminant);

            // Calculate the two possible intersection parameters.
            const double t1 = (-b - sqrtD) / (2.0 * a);
            const double t2 = (-b + sqrtD) / (2.0 * a);

            // Select the closest root within the requested interval.
            double t = t1;

            if (!(tMin < t && t < tMax)) {
                t = t2;

                if (!(tMin < t && t < tMax)) {
                    return std::nullopt;
                }
            }

            // Calculate the intersection point and outward surface normal.
            const vec3 point = ray.at(t);
            const vec3 outwardNormal = normalAt(point);

            // Orient the normal against the incoming ray.
            // Preserve the original surface orientation for refraction.
            const bool frontFace = ray.getDirection().dot(outwardNormal) < 0.0;
            const vec3 normal = frontFace ? outwardNormal : -outwardNormal;

            return HitRecord{t, point, normal, material, frontFace};
        }

        /**
         * @brief Calculates the outward-facing normal at a surface point.
         *
         * Uses the formula N = (P - C) / radius.
         *
         * @param point Position on the sphere's surface.
         * @pre The supplied point lies on the sphere's surface.
         * @return The outward-facing unit normal, up to floating-point error.
         */
        [[nodiscard]] constexpr vec3 normalAt(const vec3& point) const noexcept {
            return (point - center) / radius;
        }
    };
}

#endif // DISTRIBUTEDRAYTRACER_SPHERE_HPP
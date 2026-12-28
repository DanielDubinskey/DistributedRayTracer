//
// Created by Daniel on 05/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_VEC3_H
#define DISTRIBUTEDRAYTRACER_VEC3_H

#include <cmath>
#include <optional>
#include <stdexcept>
#include <algorithm>

namespace rt {

    /**
     * @brief A three-dimensional mathematical vector.
     *
     * Used throughout the rendering engine to represent positions,
     * directions, surface normals, displacements and RGB colors.
     *
     * Provides arithmetic, geometric and optical operations.
     * Components are unrestricted and publicly accessible.
     */
    class vec3 {
    public:
        double x, y, z;

        /** @brief Constructs the zero vector (0, 0, 0). */
        constexpr vec3() noexcept : x(0.0), y(0.0), z(0.0) {}

        /** @brief Constructs a vector from three components. */
        constexpr vec3(double x, double y, double z) noexcept : x(x), y(y), z(z) {}

        /** @brief Returns the component-wise sum of two vectors. */
        constexpr vec3 operator+(const vec3& v) const noexcept {
            vec3 result = *this;
            result += v;
            return result;
        }

        /** @brief Returns the component-wise difference of two vectors. */
        constexpr vec3 operator-(const vec3& v) const noexcept {
            vec3 result = *this;
            result -= v;
            return result;
        }

        /** @brief Returns a vector pointing in the opposite direction. */
        constexpr vec3 operator-() const noexcept {
            return {-x, -y, -z};
        }

        /** @brief Returns a vector multiplied by a scalar. */
        constexpr vec3 operator*(const double scalar) const noexcept {
            vec3 result = *this;
            result *= scalar;
            return result;
        }

        /**
         * @brief Returns a vector divided by a scalar.
         * @throws std::domain_error If the scalar is zero.
         */
        constexpr vec3 operator/(const double scalar) const {
            vec3 result = *this;
            result /= scalar;
            return result;
        }

        /**
         * @brief Adds another vector to this vector in place.
         * @return Reference to the modified vector.
         */
        constexpr vec3& operator+=(const vec3& v) noexcept {
            x += v.x;
            y += v.y;
            z += v.z;
            return *this;
        }

        /**
         * @brief Subtracts another vector from this vector in place.
         * @return Reference to the modified vector.
         */
        constexpr vec3& operator-=(const vec3& v) noexcept {
            x -= v.x;
            y -= v.y;
            z -= v.z;
            return *this;
        }

        /**
         * @brief Multiplies this vector by a scalar in place.
         * @return Reference to the modified vector.
         */
        constexpr vec3& operator*=(const double scalar) noexcept {
            x *= scalar;
            y *= scalar;
            z *= scalar;
            return *this;
        }

        /**
         * @brief Divides this vector by a scalar in place.
         * @return Reference to the modified vector.
         * @throws std::domain_error If the scalar is zero.
         */
        constexpr vec3& operator/=(const double scalar) {
            if (scalar == 0.0) {
                throw std::domain_error("Division by zero");
            }

            x /= scalar;
            y /= scalar;
            z /= scalar;
            return *this;
        }

        /**
         * @brief Calculates the squared Euclidean length.
         *
         * Useful when comparing vector lengths without computing
         * an unnecessary square root.
         */
        [[nodiscard]] constexpr double lengthSquared() const noexcept {
            return dot(*this);
        }

        /** @brief Calculates the Euclidean length of the vector. */
        [[nodiscard]] double length() const noexcept {
            return std::sqrt(lengthSquared());
        }

        /**
         * @brief Returns a unit vector with the same direction.
         *
         * The original vector remains unchanged.
         *
         * @pre The calculated length must be finite and nonzero
         *      for a valid unit vector to be produced.
         * @throws std::domain_error If the calculated length is zero.
         */
        [[nodiscard]] vec3 normalized() const {
            return *this / length();
        }

        /**
         * @brief Calculates the dot product with another vector.
         *
         * For two unit vectors, the result represents the cosine
         * of the angle between them, up to floating-point error.
         *
         * @param other The second vector.
         * @return The scalar dot product.
         */
        [[nodiscard]] constexpr double dot(const vec3& other) const noexcept {
            return x * other.x + y * other.y + z * other.z;
        }

        /**
         * @brief Reflects this vector around a surface normal.
         *
         * Uses the formula R = D - 2(D dot N)N.
         *
         * @param normal The unit surface normal.
         * @pre The normal must be normalized.
         * @return The reflected direction.
         */
        [[nodiscard]] constexpr vec3 reflect(const vec3& normal) const noexcept {
            return *this - normal * (2.0 * dot(normal));
        }

        /**
         * @brief Calculates the refracted direction using Snell's law.
         *
         * @param normal The unit normal opposing the incoming direction.
         * @param eta Ratio of incoming to outgoing refractive indices.
         *
         * @pre Both the incoming direction and normal must be normalized.
         * @pre eta must be positive and finite.
         *
         * @return The refracted direction, or std::nullopt if total
         *         internal reflection is detected.
         */
        [[nodiscard]] std::optional<vec3> refract(const vec3& normal, const double eta) const noexcept {
            const double cosTheta = std::min(-dot(normal), 1.0);

            const vec3 rPerpendicular = (*this + normal * cosTheta) * eta;

            const double k = 1.0 - rPerpendicular.lengthSquared();

            if (k < 0.0) {
                return std::nullopt;
            }

            const vec3 rParallel = normal * (-std::sqrt(k));

            return rPerpendicular + rParallel;
        }
    };

    /** @brief Supports scalar multiplication with the scalar on the left. */
    constexpr vec3 operator*(const double scalar, const vec3& right) noexcept {
        return right * scalar;
    }

}

#endif // DISTRIBUTEDRAYTRACER_VEC3_H
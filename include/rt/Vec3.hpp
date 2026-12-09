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


    class Vec3 {
    public:
        double x, y, z;
        constexpr Vec3() noexcept: x(0.0), y(0.0), z(0.0) {}
        constexpr Vec3(double x, double y, double z) noexcept: x(x), y(y), z(z)  {}
        constexpr Vec3 operator+(const Vec3 &v) const noexcept{
            Vec3 result = *this;
            result += v;
            return result;
        }
        constexpr Vec3 operator-(const Vec3 &v) const noexcept{
            Vec3 result = *this;
            result -= v;
            return result;
        }
        constexpr Vec3 operator-() const noexcept{
            return {-x, -y, -z};
        }
        constexpr Vec3 operator*(double const scalar) const noexcept{
            Vec3 result = *this;
            result *= scalar;
            return result;
        }
        constexpr Vec3 operator/(double const scalar) const{
            Vec3 result = *this;
            result /= scalar;
            return result;
        }
        constexpr Vec3& operator+=(const Vec3 &v) noexcept{
            x += v.x;
            y += v.y;
            z += v.z;
            return *this;
        }
        constexpr Vec3& operator-=(const Vec3 &v) noexcept{
            x -= v.x;
            y -= v.y;
            z -= v.z;
            return *this;
        }
        constexpr Vec3& operator*=(const double scalar) noexcept{
            x *= scalar;
            y *= scalar;
            z *= scalar;
            return *this;
        }
        constexpr Vec3& operator/=(const double scalar) {
            if (scalar == 0.0) {
                throw std::domain_error("Division by zero");
            }
            x /= scalar;
            y /= scalar;
            z /= scalar;
            return *this;
        }

        [[nodiscard]] constexpr double lengthSquared() const noexcept {
            return dot(*this);
        }
        [[nodiscard]] double length() const noexcept {
            return std::sqrt(lengthSquared());
        }

        [[nodiscard]]  Vec3 normalized() const {
            return *this/length();
        }

        [[nodiscard]] constexpr double dot(const Vec3& other) const noexcept {
            return x*other.x + y*other.y + z*other.z;
        }

        [[nodiscard]] constexpr Vec3 reflect(const Vec3& normal) const noexcept {
            return *this - normal * (2.0 * dot(normal));
        }

        [[nodiscard]] std::optional<Vec3> refract(const Vec3& normal, double const eta) const noexcept {
            const double cosTheta = std::min(-dot(normal), 1.0);
            const Vec3 rPerpendicular = (*this + normal * cosTheta) * eta;
            const double k = 1 - rPerpendicular.lengthSquared();
            if (k < 0.0) {
                return std::nullopt;
            }
            const Vec3 rParallel = normal * (-std::sqrt(k));
            return rPerpendicular + rParallel;
        }

    };

    constexpr  Vec3 operator*(double const scalar, const Vec3& right) noexcept{
        return right * scalar;
    }

}

#endif //DISTRIBUTEDRAYTRACER_VEC3_H

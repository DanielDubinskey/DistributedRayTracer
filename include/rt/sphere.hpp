//
// Created by Daniel on 06/12/2026.
//

#ifndef DISTRIBUTEDRAYTRACER_SPHERE_HPP
#define DISTRIBUTEDRAYTRACER_SPHERE_HPP
#include "Vec3.hpp"
#include <cmath>
#include <optional>
#include <stdexcept>
#include "hittable.hpp"
#include "hit_record.hpp"
#include "material.hpp"
#include "ray.hpp"

namespace rt {
    class Sphere : public Hittable {
    private:
        Vec3 center;
        double radius;
        Material material;

        static double validateSphere(const double radius) {
            if (radius <= 0 || !std::isfinite(radius)) {
                throw std::invalid_argument("Radius must be positive and finite");
            }
            return radius;
        }
    public:
        Sphere(const Vec3& center, double radius, const Material& material = Material{Color{0.8, 0.2, 0.2}}) : center(center), radius(validateSphere(radius)), material(material) {}
        [[nodiscard]] constexpr Vec3 getCenter() const noexcept { return center; }
        [[nodiscard]] constexpr double getRadius() const noexcept { return radius; }

        [[nodiscard]] std::optional<HitRecord> hit(const Ray& ray, const double tMin, const double tMax) const noexcept override{
            const Vec3 oc = ray.getOrigin() - center;
            const double a = ray.getDirection().lengthSquared();
            const double b = 2.0 * oc.dot(ray.getDirection());
            const double c = oc.lengthSquared() - radius*radius;

            const double discriminant = b*b - 4*a*c;
            if (discriminant < 0 || a == 0) {
                return std::nullopt;
            }

            const double sqrtD = std::sqrt(discriminant);

            const double t1 = (-b - sqrtD) / (2.0 * a);
            const double t2 = (-b + sqrtD) / (2.0 * a);


            double t = t1;

            if (!(tMin < t && t < tMax)) {
                t = t2;

                if (!(tMin < t && t < tMax)) {
                    return std::nullopt;
                }
            }

            const Vec3 point = ray.at(t);
            const Vec3 outwardNormal = normalAt(point);
            const bool frontFace = ray.getDirection().dot(outwardNormal) < 0.0;
            const Vec3 normal = frontFace ? outwardNormal : -outwardNormal;

            return HitRecord{t, point, normal, material, frontFace};

        }

        [[nodiscard]] constexpr Vec3 normalAt(const Vec3& point) const noexcept{
            return (point - center)/radius;
        }

    };
}

#endif //DISTRIBUTEDRAYTRACER_SPHERE_HPP

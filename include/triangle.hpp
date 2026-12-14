#pragma once

#include <cmath>
#include <limits>

#include "material.hpp"
#include "ray.hpp"
#include "vec3.hpp"

class Triangle : public RayCollidable {
public:
    Triangle(const Vec3& a, const Vec3& b, const Vec3& c, const Material* material) noexcept
        : RayCollidable{material}, a{a}, b{b}, c{c}, normal{normalize(cross(b - a, c - a))} {}

    bool collide(const Ray& ray, const Interval& interval, RayCollision& collision) const noexcept override {
        Vec3 edge1 = b - a;
        Vec3 edge2 = c - a;

        Vec3 ray_cross_edge2 = cross(ray.direction, edge2);
        float determinant = dot(edge1, ray_cross_edge2);

        if (std::abs(determinant) < std::numeric_limits<float>::epsilon()) {
            return false;
        }

        float inverse_determinant = 1.0F / determinant;
        Vec3 s = ray.origin - a;
        float u = inverse_determinant * dot(s, ray_cross_edge2);

        if (u < 0.0F || u > 1.0F) {
            return false;
        }

        Vec3 s_cross_edge1 = cross(s, edge1);
        float v = inverse_determinant * dot(ray.direction, s_cross_edge1);

        if (v < 0.0F || u + v > 1.0F) {
            return false;
        }

        float t = inverse_determinant * dot(edge2, s_cross_edge1);
        if (!interval.surrounds(t)) {
            return false;
        }

        collision.t = t;
        collision.position = ray.at(t);
        collision.normal = normal;
        collision.backfacing = dot(collision.normal, ray.direction) > 0.0F;
        collision.material = material;

        if (collision.backfacing) {
            collision.normal = -collision.normal;
        }

        return true;
    }

private:
    Vec3 a;
    Vec3 b;
    Vec3 c;
    Vec3 normal;
};
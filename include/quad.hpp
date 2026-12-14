#pragma once

#include "material.hpp"
#include "ray.hpp"
#include "triangle.hpp"
#include "vec3.hpp"

class Quad : public RayCollidable {
public:
    Quad(const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& d, const Material* material) noexcept
        : RayCollidable{material}, tri1{a, b, c, material}, tri2{c, d, a, material} {}

    bool collide(const Ray& ray, const Interval& interval, RayCollision& collision) const noexcept override {
        if (tri1.collide(ray, interval, collision)) {
            return true;
        }

        if (tri2.collide(ray, interval, collision)) {
            return true;
        }

        return false;
    }

private:
    Triangle tri1;
    Triangle tri2;
};
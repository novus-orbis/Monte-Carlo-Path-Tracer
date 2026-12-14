#pragma once

#include <cmath>

#include "material.hpp"
#include "ray.hpp"
#include "vec3.hpp"

class Sphere : public RayCollidable {
public:
    Sphere(const Vec3& position, float radius, const Material* material) noexcept
        : RayCollidable{material}, position{position}, radius{radius} {}

    bool collide(const Ray& ray, const Interval& interval, RayCollision& collision) const noexcept override {
        Vec3 oc = position - ray.origin;

        float a = ray.direction.length_squared();
        float b = dot(oc, ray.direction);
        float c = oc.length_squared() - radius * radius;

        float discriminant = b * b - a * c;
        if (discriminant < 0.0F) {
            return false;
        }

        float sqrt_discriminant = std::sqrt(discriminant);
        float root = (b - sqrt_discriminant) / a;
        if (!interval.surrounds(root)) {
            root = (b + sqrt_discriminant) / a;
            if (!interval.surrounds(root)) {
                return false;
            }
        }

        collision.t = root;
        collision.position = ray.at(collision.t);
        collision.normal = (collision.position - position) / radius;
        collision.backfacing = dot(collision.normal, ray.direction) > 0.0F;
        collision.material = material;

        if (collision.backfacing) {
            collision.normal = -collision.normal;
        }

        return true;
    }

private:
    Vec3 position;
    float radius;
};
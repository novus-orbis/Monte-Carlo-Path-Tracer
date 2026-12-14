#pragma once

#include "interval.hpp"
#include "vec3.hpp"

class Ray {
public:
    Ray() = default;

    Ray(const Vec3& origin, const Vec3& direction) noexcept
        : origin{origin}, direction{direction} {}

    Vec3 at(float t) const noexcept {
        return origin + t * direction;
    }

    Vec3 origin;
    Vec3 direction;
};

class Material;

struct RayCollision {
    Vec3 position;
    Vec3 normal;
    bool backfacing;
    float t;
    const Material* material;
};

class RayCollidable {
public:
    RayCollidable(const Material* material = nullptr) noexcept
        : material{material} {}

    virtual ~RayCollidable() noexcept = default;

    virtual bool collide(const Ray& ray, const Interval& interval, RayCollision& collision) const noexcept = 0;

protected:
    const Material* material;
};
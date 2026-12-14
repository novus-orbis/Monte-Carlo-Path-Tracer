#pragma once

#include <cmath>

#include "random.hpp"
#include "ray.hpp"
#include "vec3.hpp"

class Material {
public:
    virtual ~Material() noexcept = default;

    virtual bool scatter(const Ray&, const RayCollision&, Color&, Ray&) const noexcept {
        return false;
    }

    virtual Color emit(const Ray&, const RayCollision&) const noexcept {
        return Color();
    }

protected:
    static Ray spawn_ray(const RayCollision& collision, const Vec3& direction, float bias) noexcept {
        return Ray(collision.position + collision.normal * bias, direction);
    }

    static Ray offset_ray(const Vec3& position, const Vec3& direction, const Vec3& normal, float epsilon) {
        if (dot(normal, direction) > 0.0F) {
            return Ray(position + normal * epsilon, direction);
        }

        return Ray(position - normal * epsilon, direction);
    }
};

class Emissive : public Material {
public:
    Emissive(const Color& color, float strength) noexcept
        : color{color}, strength{strength} {}

    Color emit(const Ray&, const RayCollision&) const noexcept override {
        return color * strength;
    };
    
private:
    Color color;
    float strength;
};

class Diffuse : public Material {
public:
    Diffuse(const Color& color) noexcept
        : color{color} {}

    bool scatter(const Ray&, const RayCollision& collision, Color& attenuation, Ray& outgoing) const noexcept override {
        Vec3 direction = collision.normal + Vec3::random_unit_vector();

        if (direction.near_zero()) {
            direction = collision.normal;
        }

        attenuation = color;
        outgoing = spawn_ray(collision, direction, 0.001F);

        return true;
    }

private:
    Color color;
};

class Metallic : public Material {
public:
    Metallic(const Color& color, float roughness) noexcept
        : color{color}, roughness(roughness) {}

    bool scatter(const Ray& incoming, const RayCollision& collision, Color& attenuation, Ray& outgoing) const noexcept override {
        Vec3 reflected = normalize(reflect(incoming.direction, collision.normal)) + roughness * Vec3::random_unit_vector();

        attenuation = color;
        outgoing = spawn_ray(collision, reflected, 0.001F);

        return dot(outgoing.direction, collision.normal) > 0.0F;
    }

private:
    Color color;
    float roughness;
};

class Glass : public Material {
public:
    Glass(const Color& color, float ior) noexcept
        : color{color}, ior{ior} {}

    bool scatter(const Ray& incoming, const RayCollision& collision, Color& attenuation, Ray& outgoing) const noexcept override {
        float eta = collision.backfacing ? ior : 1.0F / ior;

        Vec3 incident = normalize(incoming.direction);
        float cos_theta = std::fmin(-dot(incident, collision.normal), 1.0F);

        if (eta * eta * (1.0F - cos_theta * cos_theta) > 1.0F || Random::random() < schlick_fresnel(cos_theta, eta)) {
            attenuation = Color(1.0F);
            outgoing = spawn_ray(collision, reflect(incident, collision.normal), 0.001F);
        } else {
            attenuation = color;
            outgoing = spawn_ray(collision, refract(incident, collision.normal, eta), -0.001F);
        }

        return true;
    }

private:
    Color color;
    float ior;

    static float schlick_fresnel(float cos_theta, float ior) noexcept {
        float r0 = (1.0F - ior) / (1.0F + ior);
        r0 *= r0;
        return r0 + (1.0F - r0) * std::pow(1.0F - cos_theta, 5.0F);
    }
};
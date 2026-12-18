#pragma once

#include "ray.hpp"
#include "vec3.hpp"
#include "vec4.hpp"

class Camera {
public:
    Camera(const Vec3& origin, const Vec3& rotation, int width, int height,
           float focal_length, float sensor_width = 36.0F) noexcept
        : origin{origin}, rotation{quaternion_from_euler(rotation)},
          width{static_cast<float>(width)}, height{static_cast<float>(height)},
          focal_length{focal_length}, sensor_width{sensor_width}, sensor_height{sensor_width * static_cast<float>(height) / width} {}

    Ray ray_at_pixel(float x, float y, float filter_width) const noexcept {
        float jitter_x = Random::random(-filter_width * 0.5F, filter_width * 0.5F);
        float jitter_y = Random::random(-filter_width * 0.5F, filter_width * 0.5F);

        float sensor_x = (x + 0.5F - 0.5F * width + jitter_x) / width * sensor_width;
        float sensor_y = (0.5F * height - (y + 0.5F) + jitter_y) / width * sensor_height;

        return Ray(origin, rotate(Vec3(sensor_x, sensor_y, -focal_length), rotation));
    }

    float get_width() const noexcept {
        return width;
    }

    float get_height() const noexcept {
        return height;
    }

private:
    Vec3 origin;
    Quaternion rotation;
    float width;
    float height;
    float focal_length;
    float sensor_width;
    float sensor_height;
};
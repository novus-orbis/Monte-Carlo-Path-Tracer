#pragma once

#include <memory>
#include <vector>

#include "ray.hpp"
#include "vec3.hpp"

class World : public RayCollidable {
public:
    World(Color background_color = Color(0.0F, 0.0F, 0.0F)) noexcept
        : RayCollidable{}, background_color{background_color} {}

    bool collide(const Ray& ray, const Interval& interval, RayCollision& collision) const noexcept override {
        bool collision_occurred = false;
        float closest_collision = interval.max;

        for (const auto& object : objects) {
            RayCollision temp_collision;
            if (object->collide(ray, Interval(interval.min, closest_collision), temp_collision)) {
                collision_occurred = true;
                closest_collision = temp_collision.t;
                collision = temp_collision;
            }
        }

        return collision_occurred;
    }

    void add(std::unique_ptr<RayCollidable> object) {
        objects.push_back(std::move(object));
    }

    Color get_background_color() const noexcept {
        return background_color;
    }

private:
    std::vector<std::unique_ptr<RayCollidable>> objects;
    Color background_color;
};
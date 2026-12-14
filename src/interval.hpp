#pragma once

class Interval {
public:
    Interval(float min, float max) noexcept
        : min{min}, max{max} {}

    bool contains(float x) const noexcept {
        return x >= min && x <= max;
    }

    bool surrounds(float x) const noexcept {
        return x > min && x < max;
    }

    float min;
    float max;
};
#pragma once

#include <cstdint>

class Random {
public:
    Random(std::uint32_t seed = 0) noexcept
        : state{seed} {}

    std::uint32_t integer() const noexcept {
        state =	1664525U * state + 1013904223U;
        return state;
    }

    std::uint32_t integer(std::uint32_t min, std::uint32_t max) const noexcept {
        return (integer() + min) % (max - min + 1);
    }

    float real() const noexcept {
        return integer() / 4294967296.0F;
    }

    float real(float min, float max) const noexcept {
        return min + real() * (max - min);
    }

    static float random() noexcept {
        return rng.real();
    }

    static float random(float min, float max) noexcept {
        return rng.real(min, max);
    }

private:
    mutable std::uint32_t state;

    static thread_local Random rng;
};

thread_local Random Random::rng = Random();
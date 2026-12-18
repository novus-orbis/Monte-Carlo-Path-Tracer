#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <format>
#include <fstream>
#include <system_error>
#include <vector>

#include "camera.hpp"
#include "material.hpp"
#include "ray.hpp"
#include "quad.hpp"
#include "sphere.hpp"
#include "triangle.hpp"
#include "vec3.hpp"
#include "world.hpp"

struct RenderParameters {
    int samples = 128;
    int ray_depth = 6;
    float filter_width = 1.0F;
};

class RenderBuffer {
public:
    RenderBuffer(std::size_t width, std::size_t height)
        : pixels{std::vector<float>(width * height * 3)}, width{width}, height{height} {}

    std::size_t get_width() const noexcept {
        return width;
    }

    std::size_t get_height() const noexcept {
        return height;
    }

    float& pixel_at(std::size_t x, std::size_t y, std::size_t channel) noexcept {
        return pixels[(x + width * y) * 3 + channel];
    }

    const float& pixel_at(std::size_t x, std::size_t y, std::size_t channel) const noexcept {
        return pixels[(x + width * y) * 3 + channel];
    }

    void set_color_at(std::size_t x, std::size_t y, const Color& color) noexcept {
        std::size_t i = (x + width * y) * 3;
        pixels[i] = color.x;
        pixels[i + 1] = color.y;
        pixels[i + 2] = color.z;
    }

    float* get_raw_buffer() noexcept {
        return pixels.data();
    }

    const float* get_raw_buffer() const noexcept {
        return pixels.data();
    }

    void write_ppm(const char* path) {
        std::ofstream file = std::ofstream(path, std::ios::binary);
        if (!file.is_open()) {
            throw std::system_error(errno, std::generic_category(), std::format("Failed to open '{}'", path));
        }

        file << "P6\n" << width << ' ' << height << "\n255\n";

        auto gamma_correct = [](float linear) {
            return linear <= 0.0031308F ? 12.92F * linear : 1.055F * std::pow(linear, 1.0F / 2.4F) - 0.055F;
        };

        for (std::size_t y = 0; y < height; ++y) {
            for (std::size_t x = 0; x < width; ++x) {
                std::size_t i = (x + width * y) * 3;

                std::uint8_t px[] = {
                    static_cast<std::uint8_t>(255 * gamma_correct(std::clamp(pixels[i], 0.0F, 1.0F))),
                    static_cast<std::uint8_t>(255 * gamma_correct(std::clamp(pixels[i + 1], 0.0F, 1.0F))),
                    static_cast<std::uint8_t>(255 * gamma_correct(std::clamp(pixels[i + 2], 0.0F, 1.0F))),
                };

                file.write(reinterpret_cast<const char*>(px), 3);
            }
        }
    }

    void write_pfm(const char* path) {
        std::ofstream file = std::ofstream(path, std::ios::binary);
        if (!file.is_open()) {
            throw std::system_error(errno, std::generic_category(), std::format("Failed to open '{}'", path));
        }

        file << "PF\n" << width << ' ' << height << "\n-1.0\n";

        for (std::size_t y = height; y-- > 0;) {
            for (std::size_t x = 0; x < width; ++x) {
                std::size_t i = (x + width * y) * 3;
                file.write(reinterpret_cast<const char*>(pixels.data() + i), 3 * sizeof(float));
            }
        }
    }

private:
    std::vector<float> pixels;
    std::size_t width;
    std::size_t height;
};

inline RenderBuffer render(const Camera& camera, const World& world, const RenderParameters& parameters) {
    auto ray_contribution = [](const Ray& ray, const World& world, int depth) {
        Ray current_ray = ray;
        Color throughput = Color(1.0F);
        Color radiance = Color(0.0F);

        for (int i = 0; i < depth; ++i) {
            RayCollision collision;

            if (!world.collide(current_ray, Interval(0.001F, std::numeric_limits<float>::infinity()), collision)) {
                radiance += throughput * world.get_background_color();
                break;
            }

            Color attenuation;
            Ray outgoing;

            radiance += throughput * collision.material->emit(current_ray, collision);

            if (!collision.material->scatter(current_ray, collision, attenuation, outgoing)) {
                break;
            }
            
            throughput *= attenuation;
            current_ray = outgoing;
        }

        return radiance;
    };

    RenderBuffer buffer = RenderBuffer(camera.get_width(), camera.get_height());

    for (std::size_t y = 0; y < buffer.get_height(); ++y) {
        for (std::size_t x = 0; x < buffer.get_width(); ++x) {
            Color color;
            
            for (int i = 0; i < parameters.samples; ++i) {
                Ray ray = camera.ray_at_pixel(x, y, parameters.filter_width);
                color += ray_contribution(ray, world, parameters.ray_depth);
            }

            buffer.set_color_at(x, y, color / parameters.samples);
        }
    }

    return buffer;
}
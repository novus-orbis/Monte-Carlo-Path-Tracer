#pragma once

#include <cmath>
#include <numbers>

#include "vec3.hpp"

class Vec4 {
public:
    Vec4() = default;

    explicit Vec4(float scalar) noexcept
        : x{scalar}, y{scalar}, z{scalar}, w{scalar} {}

    Vec4(float x, float y, float z, float w) noexcept
        : x{x}, y{y}, z{z}, w{w} {}

    Vec4 operator-() const noexcept {
        return Vec4(-x, -y, -z, -w);
    }

    Vec4& operator+=(const Vec4& b) noexcept {
        x += b.x;
        y += b.y;
        z += b.z;
        w += b.w;
        return *this;
    }

    Vec4& operator+=(float b) noexcept {
        x += b;
        y += b;
        z += b;
        w += b;
        return *this;
    }

    Vec4& operator-=(const Vec4& b) noexcept {
        x -= b.x;
        y -= b.y;
        z -= b.z;
        w -= b.w;
        return *this;
    }

    Vec4& operator-=(float b) noexcept {
        x -= b;
        y -= b;
        z -= b;
        w -= w;
        return *this;
    }

    Vec4& operator*=(const Vec4& b) noexcept {
        x *= b.x;
        y *= b.y;
        z *= b.z;
        w *= b.w;
        return *this;
    }

    Vec4& operator*=(float b) noexcept {
        x *= b;
        y *= b;
        z *= b;
        w *= b;
        return *this;
    }

    Vec4& operator/=(const Vec4& b) noexcept {
        x /= b.x;
        y /= b.y;
        z /= b.z;
        w /= b.w;
        return *this;
    }

    Vec4& operator/=(float b) noexcept {
        x /= b;
        y /= b;
        z /= b;
        w /= b;
        return *this;
    }

    float length_squared() const noexcept {
        return x * x + y * y + z * z + w * w;
    }

    float length() const noexcept {
        return std::sqrt(length_squared());
    }

    float x;
    float y;
    float z;
    float w;
};

inline Vec4 operator+(const Vec4& a, const Vec4& b) noexcept {
    return Vec4(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
}

inline Vec4 operator+(const Vec4& a, float b) noexcept {
    return Vec4(a.x + b, a.y + b, a.z + b, a.w + b);
}

inline Vec4 operator+(float a, const Vec4& b) noexcept {
    return Vec4(a + b.x, a + b.y, a + b.z, a + b.w);
}

inline Vec4 operator-(const Vec4& a, const Vec4& b) noexcept {
    return Vec4(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w);
}

inline Vec4 operator-(const Vec4& a, float b) noexcept {
    return Vec4(a.x - b, a.y - b, a.z - b, a.w - b);
}

inline Vec4 operator-(float a, const Vec4& b) noexcept {
    return Vec4(a - b.x, a - b.y, a - b.z, a - b.w);
}

inline Vec4 operator*(const Vec4& a, const Vec4& b) noexcept {
    return Vec4(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w);
}

inline Vec4 operator*(const Vec4& a, float b) noexcept {
    return Vec4(a.x * b, a.y * b, a.z * b, a.w * b);
}

inline Vec4 operator*(float a, const Vec4& b) noexcept {
    return Vec4(a * b.x, a * b.y, a * b.z, a * b.w);
}

inline Vec4 operator/(const Vec4& a, const Vec4& b) noexcept {
    return Vec4(a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w);
}

inline Vec4 operator/(const Vec4& a, float b) noexcept {
    return Vec4(a.x / b, a.y / b, a.z / b, a.w / b);
}

inline Vec4 operator/(float a, const Vec4& b) noexcept {
    return Vec4(a / b.x, a / b.y, a / b.z, a / b.w);
}

inline float dot(const Vec4& a, const Vec4& b) noexcept {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

inline Vec4 normalize(const Vec4& a) noexcept {
    return a / a.length();
}

using Quaternion = Vec4;

inline Quaternion quaternion_from_euler(const Vec3& rotation) noexcept {
    static constexpr float half_deg2rads_factor = std::numbers::pi_v<float> / 360.0F;

    float sin_x = std::sin(half_deg2rads_factor * rotation.x);
    float cos_x = std::cos(half_deg2rads_factor * rotation.x);

    float sin_y = std::sin(half_deg2rads_factor * rotation.y);
    float cos_y = std::cos(half_deg2rads_factor * rotation.y);
    
    float sin_z = std::sin(half_deg2rads_factor * rotation.z);
    float cos_z = std::cos(half_deg2rads_factor * rotation.z);

    return Quaternion(sin_x * cos_y * cos_z - cos_x * sin_y * sin_z, cos_x * sin_y * cos_z + sin_x * cos_y * sin_z,
                      cos_x * cos_y * sin_z - sin_x * sin_y * cos_z, cos_x * cos_y * cos_z + sin_x * sin_y * sin_z);
}

inline Vec3 rotate(const Vec3& vector, const Quaternion& quaternion) noexcept {
    Vec3 u = {quaternion.x, quaternion.y, quaternion.z};
    float s = quaternion.w;
    return 2.0F * dot(u, vector) * u + (s * s - dot(u, u)) * vector + 2.0F * s * cross(u, vector);
}
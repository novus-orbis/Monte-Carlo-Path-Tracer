#pragma once

#include <cmath>
#include <limits>

#include "random.hpp"

class Vec3;

inline Vec3 operator+(float a, const Vec3& b) noexcept;
inline Vec3 operator-(const Vec3& a, float b) noexcept;
inline Vec3 operator*(const Vec3& a, float b) noexcept;
inline Vec3 operator/(const Vec3& a, float b) noexcept;

inline float dot(const Vec3& a, const Vec3& b) noexcept;

class Vec3 {
public:
    Vec3() = default;

    explicit Vec3(float scalar) noexcept
        : x{scalar}, y{scalar}, z{scalar} {}

    Vec3(float x, float y, float z) noexcept
        : x{x}, y{y}, z{z} {}

    Vec3 operator-() const noexcept {
        return Vec3(-x, -y, -z);
    }

    Vec3& operator+=(const Vec3& b) noexcept {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }

    Vec3& operator+=(float b) noexcept {
        x += b;
        y += b;
        z += b;
        return *this;
    }

    Vec3& operator-=(const Vec3& b) noexcept {
        x -= b.x;
        y -= b.y;
        z -= b.z;
        return *this;
    }

    Vec3& operator-=(float b) noexcept {
        x -= b;
        y -= b;
        z -= b;
        return *this;
    }

    Vec3& operator*=(const Vec3& b) noexcept {
        x *= b.x;
        y *= b.y;
        z *= b.z;
        return *this;
    }

    Vec3& operator*=(float b) noexcept {
        x *= b;
        y *= b;
        z *= b;
        return *this;
    }

    Vec3& operator/=(const Vec3& b) noexcept {
        x /= b.x;
        y /= b.y;
        z /= b.z;
        return *this;
    }

    Vec3& operator/=(float b) noexcept {
        x /= b;
        y /= b;
        z /= b;
        return *this;
    }

    float length_squared() const noexcept {
        return x * x + y * y + z * z;
    }

    float length() const noexcept {
        return std::sqrt(length_squared());
    }

    bool near_zero() const noexcept {
        return std::abs(x) < 1e-8F && std::abs(y) < 1e-8F && std::abs(z) < 1e-8F;
    }

    float x = 0.0F;
    float y = 0.0F;
    float z = 0.0F;

    static Vec3 random() noexcept {
        return Vec3(Random::random(), Random::random(), Random::random()) * 2.0F - 1.0F;
    }

    static Vec3 random(float min, float max) noexcept {
        return min + random() * (max - min);
    }

    static Vec3 random_unit_vector() noexcept {
        while (true) {
            Vec3 vector = random();

            float length_squared = vector.length_squared();
            if (length_squared > std::numeric_limits<float>::epsilon() && length_squared <= 1.0F) {
                return vector / std::sqrt(length_squared);
            }
        }
    }

    static Vec3 random_on_hemisphere(const Vec3& normal) noexcept {
        Vec3 vector = random_unit_vector();

        if (dot(vector, normal) > 0.0F) {
            return vector;
        }

        return -vector;
    }
};

inline Vec3 operator+(const Vec3& a, const Vec3& b) noexcept {
    return Vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vec3 operator+(const Vec3& a, float b) noexcept {
    return Vec3(a.x + b, a.y + b, a.z + b);
}

inline Vec3 operator+(float a, const Vec3& b) noexcept {
    return Vec3(a + b.x, a + b.y, a + b.z);
}

inline Vec3 operator-(const Vec3& a, const Vec3& b) noexcept {
    return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline Vec3 operator-(const Vec3& a, float b) noexcept {
    return Vec3(a.x - b, a.y - b, a.z - b);
}

inline Vec3 operator-(float a, const Vec3& b) noexcept {
    return Vec3(a - b.x, a - b.y, a - b.z);
}

inline Vec3 operator*(const Vec3& a, const Vec3& b) noexcept {
    return Vec3(a.x * b.x, a.y * b.y, a.z * b.z);
}

inline Vec3 operator*(const Vec3& a, float b) noexcept {
    return Vec3(a.x * b, a.y * b, a.z * b);
}

inline Vec3 operator*(float a, const Vec3& b) noexcept {
    return Vec3(a * b.x, a * b.y, a * b.z);
}

inline Vec3 operator/(const Vec3& a, const Vec3& b) noexcept {
    return Vec3(a.x / b.x, a.y / b.y, a.z / b.z);
}

inline Vec3 operator/(const Vec3& a, float b) noexcept {
    return Vec3(a.x / b, a.y / b, a.z / b);
}

inline Vec3 operator/(float a, const Vec3& b) noexcept {
    return Vec3(a / b.x, a / b.y, a / b.z);
}

inline float dot(const Vec3& a, const Vec3& b) noexcept {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline Vec3 cross(const Vec3& a, const Vec3& b) noexcept {
    return Vec3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

inline Vec3 normalize(const Vec3& a) noexcept {
    return a / a.length();
}

inline Vec3 reflect(const Vec3& incident, const Vec3& normal) noexcept {
    return incident - 2.0F * dot(normal, incident) * normal;
}

inline Vec3 refract(const Vec3& incident, const Vec3& normal, float eta) noexcept {
    float cos_theta = std::fmin(-dot(incident, normal), 1.0F);
    float k = 1.0F - eta * eta * (1.0F - cos_theta * cos_theta);
    
    if (k < 0.0F) {
        return reflect(incident, normal);
    }

    return eta * incident + (eta * cos_theta - std::sqrt(k)) * normal;
}

using Color = Vec3;
#pragma once

#include <cmath>
#include <limits>
#include <stdexcept>

#include "vec3.hpp"

class Mat4;

inline Mat4 operator*(const Mat4& a, const Mat4& b) noexcept;

inline Mat4 cofactor(const Mat4& a) noexcept;
inline float determinant(const Mat4& a) noexcept;

class Mat4 {
public:
    explicit Mat4(float scalar = 1.0F) noexcept
        : data{scalar, 0.0F, 0.0F, 0.0F,
               0.0F, scalar, 0.0F, 0.0F,
               0.0F, 0.0F, scalar, 0.0F,
               0.0F, 0.0F, 0.0F, scalar} {}

    Mat4(float  x0, float  x1, float  x2, float  x3,
         float  x4, float  x5, float  x6, float  x7,
         float  x8, float  x9, float x10, float x11,
         float x12, float x13, float x14, float x15) noexcept
        : data{ x0,  x1,  x2,  x3,
                x4,  x5,  x6,  x7,
                x8,  x9, x10, x11,
               x12, x13, x14, x15} {}

    Mat4& operator+=(const Mat4& b) noexcept {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                data[i][j] += b.data[i][j];
            }
        }

        return *this;
    }

    Mat4& operator-=(const Mat4& b) noexcept {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                data[i][j] -= b.data[i][j];
            }
        }

        return *this;
    }

    Mat4& operator*=(const Mat4& b) noexcept {
        *this = *this * b;
        return *this;
    }

    Mat4& operator*=(float b) noexcept {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                data[i][j] *= b;
            }
        }

        return *this;
    }

    Mat4& operator/=(float b) noexcept {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                data[i][j] /= b;
            }
        }

        return *this;
    }

    friend Mat4 cofactor(const Mat4& a) noexcept;
    friend float determinant(const Mat4& a) noexcept;

    float data[4][4];

private:
    static float cofactor_ij(const Mat4& mat, int row, int col) {
        float minor[9];
        int k = 0;

        for (int i = 0; i < 4; ++i) {
            if (i == row) {
                continue;
            }

            for (int j = 0; j < 4; ++j) {
                if (j == col) {
                    continue;
                }

                minor[k++] = mat.data[i][j];
            }
        }

        auto determinant3x3 = [](const float(&mat3)[9]) {
            float downward_sum = mat3[0] * mat3[4] * mat3[8] +
                                 mat3[1] * mat3[5] * mat3[6] +
                                 mat3[2] * mat3[3] * mat3[7];

            float upward_sum = mat3[6] * mat3[4] * mat3[2] +
                               mat3[7] * mat3[5] * mat3[0] +
                               mat3[8] * mat3[3] * mat3[1];

            return downward_sum - upward_sum;
        };

        return (row + col) % 2 == 0 ? determinant3x3(minor) : -determinant3x3(minor);
    };
};

inline Mat4 operator+(const Mat4& a, const Mat4& b) {
    Mat4 temp = a;
    return temp += b;
}

inline Mat4 operator-(const Mat4& a, const Mat4& b) {
    Mat4 temp = a;
    return temp -= b;
}

inline Mat4 operator*(const Mat4& a, const Mat4& b) noexcept {
    Mat4 result = Mat4(0.0F);

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            result.data[i][j] = a.data[i][0] * b.data[0][j] + a.data[i][1] * b.data[1][j] +
                                a.data[i][2] * b.data[2][j] + a.data[i][3] * b.data[3][j];
        }
    }

    return result;
}

inline Mat4 operator*(float a, const Mat4& b) noexcept {
    Mat4 temp = b;
    return temp *= a;
}

inline Mat4 operator*(const Mat4& a, float b) noexcept {
    Mat4 temp = a;
    return temp *= b;
}

inline Mat4 operator/(const Mat4& a, float b) noexcept {
    Mat4 temp = a;
    return temp /= b;
}

inline Mat4 cofactor(const Mat4& a) noexcept {
    Mat4 result = Mat4(0.0F);

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            result.data[i][j] = Mat4::cofactor_ij(a, i, j);
        }
    }

    return result;
}

inline Mat4 transpose(const Mat4& a) noexcept {
    return Mat4(a.data[0][0], a.data[1][0], a.data[2][0], a.data[3][0],
                a.data[0][1], a.data[1][1], a.data[2][1], a.data[3][1],
                a.data[0][2], a.data[1][2], a.data[2][2], a.data[3][2],
                a.data[0][3], a.data[1][3], a.data[2][3], a.data[3][3]);
}

inline Mat4 adjugate(const Mat4& a) noexcept {
    return transpose(cofactor(a));
}

inline float determinant(const Mat4& a) noexcept {
    return a.data[0][0] * Mat4::cofactor_ij(a, 0, 0) +
           a.data[0][1] * Mat4::cofactor_ij(a, 0, 1) +
           a.data[0][2] * Mat4::cofactor_ij(a, 0, 2) +
           a.data[0][3] * Mat4::cofactor_ij(a, 0, 3);
}

inline Mat4 inverse(const Mat4& a) {
    float det = determinant(a);
    if (std::abs(det) < std::numeric_limits<float>::epsilon()) {
        throw std::invalid_argument("matrix is not invertible");
    }

    return adjugate(a) / det;
}

inline Mat4 translation_matrix(const Vec3& translation) noexcept {
    return Mat4(1.0F, 0.0F, 0.0F, translation.x,
                0.0F, 1.0F, 0.0F, translation.y,
                0.0F, 0.0F, 1.0F, translation.z,
                0.0F, 0.0F, 0.0F,          1.0F);
}

inline Mat4 rotation_matrix(const Vec3& rotation) noexcept {
    float sin_x = std::sin(rotation.x);
    float cos_x = std::cos(rotation.x);

    float sin_y = std::sin(rotation.y);
    float cos_y = std::cos(rotation.y);

    float sin_z = std::sin(rotation.z);
    float cos_z = std::cos(rotation.z);

    return Mat4(cos_y * cos_z, -cos_y * sin_z, sin_y, 0.0F,
                cos_x * sin_z + sin_x * sin_y * cos_z,
                cos_x * cos_z - sin_x * sin_y * sin_z,
                -sin_x * cos_y, 0.0F,
                sin_x * sin_z - cos_x * sin_y * cos_z,
                sin_x * cos_z + cos_x * sin_y * sin_z,
                cos_x * cos_y, 0.0F,
                0.0F, 0.0F, 0.0F, 1.0F);
}

inline Mat4 scale_matrix(const Vec3& scale) noexcept {
    return Mat4(scale.x,    0.0F,    0.0F, 0.0F,
                   0.0F, scale.y,    0.0F, 0.0F,
                   0.0F,    0.0F, scale.z, 0.0F,
                   0.0F,    0.0F,    0.0F, 1.0F);
}

inline Mat4 transformation_matrix(const Vec3& translation, const Vec3& rotation, const Vec3& scale) noexcept {
    return translation_matrix(translation) * rotation_matrix(rotation) * scale_matrix(scale);
}
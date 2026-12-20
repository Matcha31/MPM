#pragma once
// Small fixed-size 2D linear algebra: everything MPM needs, nothing more.
// (Kept dependency-free on purpose; swap for Eigen/glm later if going 3D.)

#include <cmath>
#include <utility>

namespace mpm {

using Real = float;

// ---------------------------------------------------------------------------
// Vec2
// ---------------------------------------------------------------------------
struct Vec2 {
    Real x = 0, y = 0;

    constexpr Vec2() = default;
    constexpr Vec2(Real x_, Real y_) : x(x_), y(y_) {}

    constexpr Real& operator[](int i) { return i == 0 ? x : y; }
    constexpr Real operator[](int i) const { return i == 0 ? x : y; }

    constexpr Vec2& operator+=(Vec2 o) { x += o.x; y += o.y; return *this; }
    constexpr Vec2& operator-=(Vec2 o) { x -= o.x; y -= o.y; return *this; }
    constexpr Vec2& operator*=(Real s) { x *= s; y *= s; return *this; }
    constexpr Vec2& operator/=(Real s) { x /= s; y /= s; return *this; }
};

constexpr Vec2 operator+(Vec2 a, Vec2 b) { return {a.x + b.x, a.y + b.y}; }
constexpr Vec2 operator-(Vec2 a, Vec2 b) { return {a.x - b.x, a.y - b.y}; }
constexpr Vec2 operator-(Vec2 a) { return {-a.x, -a.y}; }
constexpr Vec2 operator*(Vec2 a, Real s) { return {a.x * s, a.y * s}; }
constexpr Vec2 operator*(Real s, Vec2 a) { return {a.x * s, a.y * s}; }
constexpr Vec2 operator/(Vec2 a, Real s) { return {a.x / s, a.y / s}; }

constexpr Real dot(Vec2 a, Vec2 b) { return a.x * b.x + a.y * b.y; }
inline Real norm(Vec2 a) { return std::sqrt(dot(a, a)); }

// ---------------------------------------------------------------------------
// Mat2 (row-major: m[row][col])
// ---------------------------------------------------------------------------
struct Mat2 {
    Real m[2][2] = {{0, 0}, {0, 0}};

    constexpr Mat2() = default;
    constexpr Mat2(Real a00, Real a01, Real a10, Real a11) : m{{a00, a01}, {a10, a11}} {}

    static constexpr Mat2 identity() { return {1, 0, 0, 1}; }
    static constexpr Mat2 diag(Real a, Real b) { return {a, 0, 0, b}; }

    constexpr Real& operator()(int r, int c) { return m[r][c]; }
    constexpr Real operator()(int r, int c) const { return m[r][c]; }

    constexpr Mat2& operator+=(const Mat2& o) {
        for (int r = 0; r < 2; ++r)
            for (int c = 0; c < 2; ++c) m[r][c] += o.m[r][c];
        return *this;
    }
    constexpr Mat2& operator*=(Real s) {
        for (auto& row : m)
            for (auto& v : row) v *= s;
        return *this;
    }
};

constexpr Mat2 operator+(Mat2 a, const Mat2& b) { return a += b; }
constexpr Mat2 operator-(const Mat2& a, const Mat2& b) {
    return {a(0, 0) - b(0, 0), a(0, 1) - b(0, 1), a(1, 0) - b(1, 0), a(1, 1) - b(1, 1)};
}
constexpr Mat2 operator*(Mat2 a, Real s) { return a *= s; }
constexpr Mat2 operator*(Real s, Mat2 a) { return a *= s; }

constexpr Mat2 operator*(const Mat2& a, const Mat2& b) {
    Mat2 r;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j) r(i, j) = a(i, 0) * b(0, j) + a(i, 1) * b(1, j);
    return r;
}

constexpr Vec2 operator*(const Mat2& a, Vec2 v) {
    return {a(0, 0) * v.x + a(0, 1) * v.y, a(1, 0) * v.x + a(1, 1) * v.y};
}

constexpr Mat2 transpose(const Mat2& a) { return {a(0, 0), a(1, 0), a(0, 1), a(1, 1)}; }
constexpr Real determinant(const Mat2& a) { return a(0, 0) * a(1, 1) - a(0, 1) * a(1, 0); }
constexpr Real trace(const Mat2& a) { return a(0, 0) + a(1, 1); }

/// a * b^T
constexpr Mat2 outer(Vec2 a, Vec2 b) { return {a.x * b.x, a.x * b.y, a.y * b.x, a.y * b.y}; }

// ---------------------------------------------------------------------------
// Decompositions
// ---------------------------------------------------------------------------

/// Polar decomposition A = R S, R a rotation, S symmetric.
struct Polar2 {
    Mat2 R;
    Mat2 S;
};

inline Polar2 polarDecompose(const Mat2& a) {
    const Real x = a(0, 0) + a(1, 1);
    const Real y = a(1, 0) - a(0, 1);
    const Real len = std::sqrt(x * x + y * y);
    Mat2 R = Mat2::identity();
    if (len > Real(1e-12)) {
        const Real c = x / len, s = y / len;
        R = {c, -s, s, c};
    }
    return {R, transpose(R) * a};
}

/// Singular value decomposition A = U diag(sigma) V^T with U, V rotations
/// and sigma.x >= sigma.y (sigma.y may be negative if det(A) < 0).
struct SVD2 {
    Mat2 U;
    Vec2 sigma;
    Mat2 V;
};

inline SVD2 svd(const Mat2& a) {
    const auto [R, S] = polarDecompose(a);

    Real c = 1, s = 0;
    Real s1 = S(0, 0), s2 = S(1, 1);
    if (std::abs(S(0, 1)) > Real(1e-6)) {
        // Jacobi rotation diagonalising the symmetric factor S.
        const Real tau = Real(0.5) * (S(0, 0) - S(1, 1));
        const Real w = std::sqrt(tau * tau + S(0, 1) * S(0, 1));
        const Real t = tau > 0 ? S(0, 1) / (tau + w) : S(0, 1) / (tau - w);
        c = 1 / std::sqrt(t * t + 1);
        s = -t * c;
        s1 = c * c * S(0, 0) - 2 * c * s * S(0, 1) + s * s * S(1, 1);
        s2 = s * s * S(0, 0) + 2 * c * s * S(0, 1) + c * c * S(1, 1);
    }

    Mat2 V;
    if (s1 < s2) {
        std::swap(s1, s2);
        V = {-s, c, -c, -s};
    } else {
        V = {c, s, -s, c};
    }
    return {R * V, {s1, s2}, V};
}

} // namespace mpm

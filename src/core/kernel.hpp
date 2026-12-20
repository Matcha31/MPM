#pragma once
// Interpolation kernel between particles and grid nodes.

#include "core/math.hpp"

#include <array>
#include <cmath>

namespace mpm {

/// Quadratic B-spline stencil: a particle touches the 3x3 nodes starting at `base`.
struct QuadraticStencil {
    int baseI = 0, baseJ = 0;
    Vec2 fx;                 ///< particle position relative to base, in cell units
    std::array<Vec2, 3> w;   ///< per-axis weights; node (i,j) weight = w[i].x * w[j].y

    static constexpr int size = 3;

    Real weight(int i, int j) const { return w[static_cast<std::size_t>(i)].x *
                                             w[static_cast<std::size_t>(j)].y; }
    /// Node position minus particle position, in cell units.
    Vec2 offset(int i, int j) const {
        return Vec2{static_cast<Real>(i), static_cast<Real>(j)} - fx;
    }
};

inline QuadraticStencil quadraticStencil(Vec2 xp, Real invDx) {
    QuadraticStencil s;
    const Vec2 xg = xp * invDx;
    s.baseI = static_cast<int>(std::floor(xg.x - Real(0.5)));
    s.baseJ = static_cast<int>(std::floor(xg.y - Real(0.5)));
    s.fx = xg - Vec2{static_cast<Real>(s.baseI), static_cast<Real>(s.baseJ)};
    for (int a = 0; a < 2; ++a) {
        const Real f = s.fx[a];
        s.w[0][a] = Real(0.5) * (Real(1.5) - f) * (Real(1.5) - f);
        s.w[1][a] = Real(0.75) - (f - 1) * (f - 1);
        s.w[2][a] = Real(0.5) * (f - Real(0.5)) * (f - Real(0.5));
    }
    return s;
}

} // namespace mpm

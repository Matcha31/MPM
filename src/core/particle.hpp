#pragma once

#include "core/math.hpp"

#include <cstdint>

namespace mpm {

using MaterialId = std::uint32_t;

/// A material point: carries mass, volume and the deformation history.
/// Plain data; all physics lives in the solver and the materials.
struct Particle {
    Vec2 x;                     ///< position
    Vec2 v;                     ///< velocity
    Mat2 F = Mat2::identity();  ///< (elastic) deformation gradient
    Mat2 C;                     ///< APIC affine velocity matrix
    Real mass = 0;
    Real volume0 = 0;           ///< rest volume (area in 2D)
    Real Jp = 1;                ///< plastic volume change (snow hardening, sand, ...)
    MaterialId material = 0;    ///< index into Simulation::materials()
};

} // namespace mpm

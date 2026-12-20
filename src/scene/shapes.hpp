#pragma once
// Particle emitters: fill simple shapes with material points.

#include "core/math.hpp"
#include "core/particle.hpp"

#include <cstddef>
#include <cstdint>

namespace mpm {

class Simulation;

struct Box {
    Vec2 min, max;
};

struct Disk {
    Vec2 center;
    Real radius = 0;
};

struct EmitParams {
    MaterialId material = 0;
    Vec2 velocity{};
    int particlesPerCellAxis = 2;  ///< 2 -> 4 particles per cell in 2D
    bool jitter = true;            ///< randomise positions inside each sub-cell
    std::uint32_t seed = 0;
};

/// Each returns the number of particles added.
std::size_t emit(Simulation& sim, const Box& box, const EmitParams& params);
std::size_t emit(Simulation& sim, const Disk& disk, const EmitParams& params);

} // namespace mpm

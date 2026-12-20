#include "scene/shapes.hpp"

#include "core/simulation.hpp"

#include <cmath>
#include <random>

namespace mpm {

namespace {

/// Sample a regular lattice over [lo, hi], keeping points accepted by `inside`.
template <typename Inside>
std::size_t sampleRegion(Simulation& sim, Vec2 lo, Vec2 hi, const EmitParams& params,
                         Inside inside) {
    const Real spacing = sim.grid().dx() / static_cast<Real>(params.particlesPerCellAxis);
    const Real volume = spacing * spacing;
    const Real mass = volume * sim.material(params.material).density();

    std::mt19937 rng(params.seed);
    std::uniform_real_distribution<Real> unit(0, 1);

    const int nx = static_cast<int>(std::ceil((hi.x - lo.x) / spacing));
    const int ny = static_cast<int>(std::ceil((hi.y - lo.y) / spacing));

    std::size_t added = 0;
    for (int i = 0; i < nx; ++i) {
        for (int j = 0; j < ny; ++j) {
            const Real ox = params.jitter ? unit(rng) : Real(0.5);
            const Real oy = params.jitter ? unit(rng) : Real(0.5);
            const Vec2 x{lo.x + (static_cast<Real>(i) + ox) * spacing,
                         lo.y + (static_cast<Real>(j) + oy) * spacing};
            if (!inside(x)) continue;

            Particle p;
            p.x = x;
            p.v = params.velocity;
            p.mass = mass;
            p.volume0 = volume;
            p.material = params.material;
            sim.addParticle(p);
            ++added;
        }
    }
    return added;
}

} // namespace

std::size_t emit(Simulation& sim, const Box& box, const EmitParams& params) {
    return sampleRegion(sim, box.min, box.max, params, [](Vec2) { return true; });
}

std::size_t emit(Simulation& sim, const Disk& disk, const EmitParams& params) {
    const Vec2 r{disk.radius, disk.radius};
    const Real r2 = disk.radius * disk.radius;
    return sampleRegion(sim, disk.center - r, disk.center + r, params, [&](Vec2 x) {
        const Vec2 d = x - disk.center;
        return dot(d, d) <= r2;
    });
}

} // namespace mpm

#include "core/simulation.hpp"

#include "core/kernel.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace mpm {

Simulation::Simulation(SimulationConfig config)
    : config_(config), grid_(config.gridResolution) {}

MaterialId Simulation::addMaterial(std::unique_ptr<Material> material) {
    if (!material) throw std::invalid_argument("addMaterial: null material");
    materials_.push_back(std::move(material));
    return static_cast<MaterialId>(materials_.size() - 1);
}

void Simulation::step() {
    particleToGrid();
    updateGrid();
    gridToParticle();
    time_ += config_.dt;
}

void Simulation::advance(Real duration) {
    const int substeps = std::max(1, static_cast<int>(std::ceil(duration / config_.dt)));
    for (int s = 0; s < substeps; ++s) step();
}

// ---------------------------------------------------------------------------
// P2G: scatter mass, momentum (APIC) and internal forces (MLS) to the grid.
// ---------------------------------------------------------------------------
void Simulation::particleToGrid() {
    grid_.clear();
    const Real dx = grid_.dx();
    const Real invDx = grid_.invDx();
    const Real dt = config_.dt;

    // TODO(perf): serial scatter. Parallelise with grid colouring / binning.
    for (const Particle& p : particles_) {
        const QuadraticStencil st = quadraticStencil(p.x, invDx);

        // MLS-MPM: the stress contribution folds into the affine momentum.
        const Mat2 tau = materials_[p.material]->kirchhoffStress(p);
        const Mat2 stress = (-dt * p.volume0 * 4 * invDx * invDx) * tau;
        const Mat2 affine = stress + p.mass * p.C;

        for (int i = 0; i < QuadraticStencil::size; ++i) {
            for (int j = 0; j < QuadraticStencil::size; ++j) {
                const Real w = st.weight(i, j);
                const Vec2 dpos = st.offset(i, j) * dx;
                GridNode& node = grid_.at(st.baseI + i, st.baseJ + j);
                node.v += w * (p.mass * p.v + affine * dpos);
                node.mass += w * p.mass;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Grid update: momentum -> velocity, external forces, boundary conditions.
// ---------------------------------------------------------------------------
void Simulation::updateGrid() {
    const int n = grid_.nodesPerAxis();
    const int b = config_.boundaryThickness;
    const Vec2 dv = config_.dt * config_.gravity;
    const bool sticky = config_.boundary == BoundaryType::Sticky;

#pragma omp parallel for schedule(static)
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            GridNode& node = grid_.at(i, j);
            if (node.mass <= 0) continue;

            node.v /= node.mass;
            node.v += dv;

            // TODO: generalise into a list of colliders (SDF-based).
            const bool wallX = (i < b && node.v.x < 0) || (i > n - 1 - b && node.v.x > 0);
            const bool wallY = (j < b && node.v.y < 0) || (j > n - 1 - b && node.v.y > 0);
            if (sticky && (wallX || wallY)) {
                node.v = {};
            } else {
                if (wallX) node.v.x = 0;
                if (wallY) node.v.y = 0;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// G2P: gather velocity + affine field, advect, update F, apply plasticity.
// ---------------------------------------------------------------------------
void Simulation::gridToParticle() {
    const Real dx = grid_.dx();
    const Real invDx = grid_.invDx();
    const Real dt = config_.dt;
    // Keep particles far enough from the edge that their stencil stays on the grid.
    const Real lo = dx, hi = Real(1) - dx;

    const auto count = static_cast<std::ptrdiff_t>(particles_.size());
#pragma omp parallel for schedule(static)
    for (std::ptrdiff_t idx = 0; idx < count; ++idx) {
        Particle& p = particles_[static_cast<std::size_t>(idx)];
        const QuadraticStencil st = quadraticStencil(p.x, invDx);

        Vec2 v;
        Mat2 B;
        for (int i = 0; i < QuadraticStencil::size; ++i) {
            for (int j = 0; j < QuadraticStencil::size; ++j) {
                const Real w = st.weight(i, j);
                const Vec2 dpos = st.offset(i, j) * dx;
                const Vec2 gv = grid_.at(st.baseI + i, st.baseJ + j).v;
                v += w * gv;
                B += w * outer(gv, dpos);
            }
        }

        p.v = v;
        p.C = (4 * invDx * invDx) * B;
        p.x += dt * p.v;
        p.x.x = std::clamp(p.x.x, lo, hi);
        p.x.y = std::clamp(p.x.y, lo, hi);

        p.F = (Mat2::identity() + dt * p.C) * p.F;
        materials_[p.material]->projectPlasticity(p);
    }
}

} // namespace mpm

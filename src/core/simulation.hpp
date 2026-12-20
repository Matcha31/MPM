#pragma once

#include "core/grid.hpp"
#include "core/math.hpp"
#include "core/particle.hpp"
#include "materials/material.hpp"

#include <memory>
#include <vector>

namespace mpm {

enum class BoundaryType {
    Sticky, ///< velocity set to zero at the walls
    Slip,   ///< only the normal component (into the wall) is removed
};

struct SimulationConfig {
    int gridResolution = 128;
    Real dt = Real(1e-4);          ///< substep size (must satisfy the CFL condition)
    Vec2 gravity{0, Real(-9.8)};
    BoundaryType boundary = BoundaryType::Slip;
    int boundaryThickness = 3;     ///< wall thickness, in cells
};

/// Owns the particles, the grid and the material table, and advances them
/// with MLS-MPM (Hu et al. 2018) using APIC transfers.
class Simulation {
public:
    explicit Simulation(SimulationConfig config = {});

    // --- setup ------------------------------------------------------------
    MaterialId addMaterial(std::unique_ptr<Material> material);
    void addParticle(const Particle& p) { particles_.push_back(p); }

    // --- time stepping ----------------------------------------------------
    /// One substep: P2G -> grid update -> G2P.
    void step();
    /// Advance by `duration` seconds using as many substeps as needed.
    void advance(Real duration);

    // Individual stages, public so they can be tested and profiled.
    void particleToGrid();
    void updateGrid();
    void gridToParticle();

    // --- access -----------------------------------------------------------
    const SimulationConfig& config() const { return config_; }
    Real time() const { return time_; }

    std::vector<Particle>& particles() { return particles_; }
    const std::vector<Particle>& particles() const { return particles_; }

    Grid& grid() { return grid_; }
    const Grid& grid() const { return grid_; }

    const Material& material(MaterialId id) const { return *materials_[id]; }
    std::size_t materialCount() const { return materials_.size(); }

private:
    SimulationConfig config_;
    Grid grid_;
    std::vector<Particle> particles_;
    std::vector<std::unique_ptr<Material>> materials_;
    Real time_ = 0;
};

} // namespace mpm

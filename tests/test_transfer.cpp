#include "core/kernel.hpp"
#include "core/simulation.hpp"
#include "materials/fixed_corotated.hpp"
#include "scene/shapes.hpp"

#include <gtest/gtest.h>

#include <memory>

using namespace mpm;

namespace {

Simulation makeJellyBlock(Vec2 gravity) {
    SimulationConfig cfg;
    cfg.gridResolution = 32;
    cfg.gravity = gravity;
    Simulation sim(cfg);
    const auto m = sim.addMaterial(std::make_unique<FixedCorotated>(1e3f, 0.2f, 1.f));
    emit(sim, Box{{0.4f, 0.4f}, {0.6f, 0.6f}}, {.material = m, .velocity = {0.3f, -0.1f}});
    return sim;
}

} // namespace

TEST(Kernel, QuadraticWeightsPartitionUnity) {
    for (Real x : {0.31f, 0.5f, 0.777f}) {
        const auto st = quadraticStencil({x, x * 0.9f}, 64.f);
        Real sum = 0;
        Vec2 firstMoment;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) {
                sum += st.weight(i, j);
                firstMoment += st.weight(i, j) * st.offset(i, j);
            }
        EXPECT_NEAR(sum, 1, 1e-5);
        EXPECT_NEAR(firstMoment.x, 0, 1e-5);
        EXPECT_NEAR(firstMoment.y, 0, 1e-5);
    }
}

TEST(Transfer, P2GConservesMassAndMomentum) {
    Simulation sim = makeJellyBlock({0, 0});
    // Deform particles so that stress and affine terms are non-trivial.
    for (auto& p : sim.particles()) {
        p.F = Mat2{1.1f, 0.05f, -0.02f, 0.95f};
        p.C = Mat2{0.3f, -0.4f, 0.2f, 0.1f};
    }

    double pMass = 0, pMomX = 0, pMomY = 0;
    for (const auto& p : sim.particles()) {
        pMass += static_cast<double>(p.mass);
        pMomX += static_cast<double>(p.mass * p.v.x);
        pMomY += static_cast<double>(p.mass * p.v.y);
    }

    sim.particleToGrid();  // grid node .v holds momentum at this point

    double gMass = 0, gMomX = 0, gMomY = 0;
    for (const auto& n : sim.grid().nodes()) {
        gMass += static_cast<double>(n.mass);
        gMomX += static_cast<double>(n.v.x);
        gMomY += static_cast<double>(n.v.y);
    }

    EXPECT_NEAR(gMass, pMass, 1e-6 * pMass);
    EXPECT_NEAR(gMomX, pMomX, 1e-5);
    EXPECT_NEAR(gMomY, pMomY, 1e-5);
}

TEST(Simulation, FreeFallMatchesGravity) {
    Simulation sim = makeJellyBlock({0, -9.8f});
    const Real v0 = sim.particles().front().v.y;
    const int steps = 100;
    for (int s = 0; s < steps; ++s) sim.step();

    double meanVy = 0;
    for (const auto& p : sim.particles()) meanVy += static_cast<double>(p.v.y);
    meanVy /= static_cast<double>(sim.particles().size());

    const double expected = static_cast<double>(v0) - 9.8 * steps * static_cast<double>(sim.config().dt);
    EXPECT_NEAR(meanVy, expected, 1e-3);
    EXPECT_NEAR(static_cast<double>(sim.time()), steps * static_cast<double>(sim.config().dt), 1e-5);
}

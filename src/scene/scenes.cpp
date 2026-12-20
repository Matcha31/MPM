#include "scene/scenes.hpp"

#include "materials/fixed_corotated.hpp"
#include "scene/shapes.hpp"

#include <memory>

namespace mpm {

namespace {

void jellyDrop(Simulation& sim) {
    const auto jelly = sim.addMaterial(std::make_unique<FixedCorotated>(
        Real(5e3), Real(0.2), Real(1), Color{230, 80, 120}));

    emit(sim, Box{{0.30f, 0.50f}, {0.50f, 0.70f}}, {.material = jelly, .seed = 1});
    emit(sim, Box{{0.45f, 0.15f}, {0.65f, 0.35f}}, {.material = jelly, .seed = 2});
}

void jellyCollision(Simulation& sim) {
    const auto soft = sim.addMaterial(std::make_unique<FixedCorotated>(
        Real(3e3), Real(0.3), Real(1), Color{240, 90, 140}));
    const auto stiff = sim.addMaterial(std::make_unique<FixedCorotated>(
        Real(2e4), Real(0.3), Real(1), Color{90, 170, 240}));

    emit(sim, Disk{{0.30f, 0.50f}, 0.12f}, {.material = soft, .velocity = {2.f, 0.5f}, .seed = 1});
    emit(sim, Disk{{0.70f, 0.55f}, 0.10f}, {.material = stiff, .velocity = {-2.f, 0.f}, .seed = 2});
}

SimulationConfig defaultConfig() { return SimulationConfig{}; }

} // namespace

const std::vector<SceneEntry>& sceneRegistry() {
    static const std::vector<SceneEntry> scenes = {
        {"jelly_drop", "Two jelly blocks falling on top of each other", defaultConfig(),
         jellyDrop},
        {"jelly_collision", "A soft and a stiff jelly disk colliding mid-air",
         SimulationConfig{.dt = Real(5e-5)}, jellyCollision},
    };
    return scenes;
}

const SceneEntry* findScene(std::string_view name) {
    for (const auto& s : sceneRegistry())
        if (s.name == name) return &s;
    return nullptr;
}

} // namespace mpm

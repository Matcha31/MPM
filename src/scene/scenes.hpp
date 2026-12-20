#pragma once
// Registry of demo scenes. Add a showcase = add one entry in scenes.cpp.

#include "core/simulation.hpp"

#include <functional>
#include <string_view>
#include <vector>

namespace mpm {

struct SceneEntry {
    std::string_view name;
    std::string_view description;
    SimulationConfig config;
    std::function<void(Simulation&)> build;
};

const std::vector<SceneEntry>& sceneRegistry();
const SceneEntry* findScene(std::string_view name);

} // namespace mpm

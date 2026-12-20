#pragma once
// Minimal software renderer: splats particles into an image and writes a PPM.
// Placeholder until a real-time viewer (OpenGL/raylib/SDL) is added.

#include "core/simulation.hpp"

#include <filesystem>

namespace mpm::app {

void writeFramePPM(const Simulation& sim, const std::filesystem::path& path, int size = 512);

} // namespace mpm::app

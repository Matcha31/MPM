#include "app/image_writer.hpp"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace mpm::app {

void writeFramePPM(const Simulation& sim, const std::filesystem::path& path, int size) {
    const auto n = static_cast<std::size_t>(size);
    std::vector<std::uint8_t> pixels(n * n * 3);
    for (std::size_t i = 0; i < pixels.size(); i += 3) {
        pixels[i] = 18;
        pixels[i + 1] = 20;
        pixels[i + 2] = 28;
    }

    const int radius = std::max(1, size / 512);
    for (const Particle& p : sim.particles()) {
        const Color c = sim.material(p.material).color();
        const int cx = static_cast<int>(p.x.x * static_cast<Real>(size));
        const int cy = size - 1 - static_cast<int>(p.x.y * static_cast<Real>(size));
        for (int dy = -radius; dy <= radius; ++dy) {
            for (int dx = -radius; dx <= radius; ++dx) {
                const int px = cx + dx, py = cy + dy;
                if (px < 0 || py < 0 || px >= size || py >= size) continue;
                const std::size_t o =
                    (static_cast<std::size_t>(py) * n + static_cast<std::size_t>(px)) * 3;
                pixels[o] = c.r;
                pixels[o + 1] = c.g;
                pixels[o + 2] = c.b;
            }
        }
    }

    std::ofstream out(path, std::ios::binary);
    if (!out) throw std::runtime_error("cannot write " + path.string());
    out << "P6\n" << size << ' ' << size << "\n255\n";
    out.write(reinterpret_cast<const char*>(pixels.data()),
              static_cast<std::streamsize>(pixels.size()));
}

} // namespace mpm::app

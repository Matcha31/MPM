#include "core/grid.hpp"

#include <algorithm>
#include <stdexcept>

namespace mpm {

Grid::Grid(int resolution)
    : res_(resolution), dx_(Real(1) / static_cast<Real>(resolution)),
      invDx_(static_cast<Real>(resolution)) {
    if (resolution < 8) throw std::invalid_argument("Grid resolution must be >= 8");
    const auto n = static_cast<std::size_t>(resolution + 1);
    nodes_.resize(n * n);
}

void Grid::clear() { std::fill(nodes_.begin(), nodes_.end(), GridNode{}); }

} // namespace mpm

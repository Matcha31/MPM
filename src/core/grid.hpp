#pragma once

#include "core/math.hpp"

#include <cassert>
#include <cstddef>
#include <vector>

namespace mpm {

struct GridNode {
    Vec2 v;        ///< holds momentum after P2G, velocity after the grid update
    Real mass = 0;
};

/// Uniform background grid covering the unit square [0,1]^2
/// with (resolution + 1)^2 nodes.
class Grid {
public:
    explicit Grid(int resolution);

    int resolution() const { return res_; }
    int nodesPerAxis() const { return res_ + 1; }
    Real dx() const { return dx_; }
    Real invDx() const { return invDx_; }

    GridNode& at(int i, int j) {
        assert(inBounds(i, j));
        return nodes_[index(i, j)];
    }
    const GridNode& at(int i, int j) const {
        assert(inBounds(i, j));
        return nodes_[index(i, j)];
    }
    bool inBounds(int i, int j) const {
        return i >= 0 && j >= 0 && i <= res_ && j <= res_;
    }

    void clear();

    std::vector<GridNode>& nodes() { return nodes_; }
    const std::vector<GridNode>& nodes() const { return nodes_; }

private:
    std::size_t index(int i, int j) const {
        return static_cast<std::size_t>(i) * static_cast<std::size_t>(res_ + 1) +
               static_cast<std::size_t>(j);
    }

    int res_;
    Real dx_;
    Real invDx_;
    std::vector<GridNode> nodes_;
};

} // namespace mpm

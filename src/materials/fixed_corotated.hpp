#pragma once

#include "materials/material.hpp"

namespace mpm {

/// Fixed-corotated hyperelasticity (Stomakhin et al. 2012).
/// Purely elastic: with a soft Young's modulus it behaves like jelly.
class FixedCorotated final : public Material {
public:
    FixedCorotated(Real youngModulus, Real poissonRatio, Real density,
                   Color color = {230, 80, 120});

    std::string_view name() const override { return "fixed-corotated"; }
    Mat2 kirchhoffStress(const Particle& p) const override;

    const LameParameters& lame() const { return lame_; }

private:
    LameParameters lame_;
};

} // namespace mpm

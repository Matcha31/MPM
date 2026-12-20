#pragma once
// Constitutive models. Each material answers two questions for the solver:
//   1. What is the stress for this particle's current deformation?
//   2. After the deformation update, how does plasticity alter F?
// Adding a new material (sand, snow, metal, ...) = one new subclass.

#include "core/math.hpp"
#include "core/particle.hpp"

#include <cstdint>
#include <string_view>

namespace mpm {

/// Lamé parameters, usually derived from Young's modulus E and Poisson ratio nu.
struct LameParameters {
    Real mu = 0;
    Real lambda = 0;

    static LameParameters fromYoungPoisson(Real E, Real nu) {
        return {E / (2 * (1 + nu)), E * nu / ((1 + nu) * (1 - 2 * nu))};
    }
};

/// Display colour, used by renderers only.
struct Color {
    std::uint8_t r = 255, g = 255, b = 255;
};

class Material {
public:
    virtual ~Material() = default;

    virtual std::string_view name() const = 0;

    /// Kirchhoff stress tau = P F^T for the particle's current state.
    virtual Mat2 kirchhoffStress(const Particle& p) const = 0;

    /// Plastic return mapping, applied to F (and Jp) after each G2P.
    /// Purely elastic materials keep the default no-op.
    virtual void projectPlasticity(Particle& /*p*/) const {}

    Real density() const { return density_; }
    Color color() const { return color_; }

protected:
    Material(Real density, Color color) : density_(density), color_(color) {}

private:
    Real density_;
    Color color_;
};

} // namespace mpm

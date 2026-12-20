#include "materials/fixed_corotated.hpp"

namespace mpm {

FixedCorotated::FixedCorotated(Real youngModulus, Real poissonRatio, Real density, Color color)
    : Material(density, color),
      lame_(LameParameters::fromYoungPoisson(youngModulus, poissonRatio)) {}

Mat2 FixedCorotated::kirchhoffStress(const Particle& p) const {
    // tau = 2 mu (F - R) F^T + lambda (J - 1) J I
    const Mat2& F = p.F;
    const Mat2 R = polarDecompose(F).R;
    const Real J = determinant(F);
    return 2 * lame_.mu * (F - R) * transpose(F) +
           lame_.lambda * (J - 1) * J * Mat2::identity();
}

} // namespace mpm

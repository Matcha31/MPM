#include "materials/fixed_corotated.hpp"

#include <gtest/gtest.h>

using namespace mpm;

TEST(FixedCorotated, ZeroStressAtRest) {
    FixedCorotated mat(1e4f, 0.3f, 1.f);
    Particle p;  // F = identity
    const Mat2 tau = mat.kirchhoffStress(p);
    for (int r = 0; r < 2; ++r)
        for (int c = 0; c < 2; ++c) EXPECT_NEAR(tau(r, c), 0, 1e-6);
}

TEST(FixedCorotated, ZeroStressUnderPureRotation) {
    FixedCorotated mat(1e4f, 0.3f, 1.f);
    Particle p;
    const Real c = std::cos(0.7f), s = std::sin(0.7f);
    p.F = Mat2{c, -s, s, c};
    const Mat2 tau = mat.kirchhoffStress(p);
    for (int r = 0; r < 2; ++r)
        for (int k = 0; k < 2; ++k) EXPECT_NEAR(tau(r, k), 0, 1e-2);
}

TEST(FixedCorotated, StretchProducesTension) {
    FixedCorotated mat(1e4f, 0.3f, 1.f);
    Particle p;
    p.F = Mat2::diag(1.2f, 1.f);
    const Mat2 tau = mat.kirchhoffStress(p);
    EXPECT_GT(tau(0, 0), 0);
    EXPECT_NEAR(tau(0, 1), 0, 1e-4);
}

#include "core/math.hpp"

#include <gtest/gtest.h>

using namespace mpm;

namespace {

void expectNear(const Mat2& a, const Mat2& b, Real tol = Real(1e-4)) {
    for (int r = 0; r < 2; ++r)
        for (int c = 0; c < 2; ++c) EXPECT_NEAR(a(r, c), b(r, c), tol) << "at (" << r << "," << c << ")";
}

const Mat2 kSamples[] = {
    Mat2::identity(),
    Mat2{2, 0, 0, 0.5f},
    Mat2{1, 0.3f, -0.2f, 1.1f},
    Mat2{0.7f, -1.2f, 0.4f, 0.9f},
    Mat2{1, 2, 3, 4},       // det < 0
    Mat2{0, 1, 1, 0},       // reflection
    Mat2{1.5f, 0.5f, 0.5f, 1.5f},
};

} // namespace

TEST(Math, PolarDecompositionReconstructs) {
    for (const Mat2& a : kSamples) {
        const auto [R, S] = polarDecompose(a);
        expectNear(R * S, a);
        expectNear(transpose(R) * R, Mat2::identity());
        EXPECT_NEAR(determinant(R), 1, 1e-5);
        EXPECT_NEAR(S(0, 1), S(1, 0), 1e-5);
    }
}

TEST(Math, SvdReconstructs) {
    for (const Mat2& a : kSamples) {
        const SVD2 d = svd(a);
        expectNear(d.U * Mat2::diag(d.sigma.x, d.sigma.y) * transpose(d.V), a);
        expectNear(transpose(d.U) * d.U, Mat2::identity());
        expectNear(transpose(d.V) * d.V, Mat2::identity());
        EXPECT_GE(d.sigma.x, d.sigma.y);
    }
}

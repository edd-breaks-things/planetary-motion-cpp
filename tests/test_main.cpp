#include <gtest/gtest.h>
#include <cmath>
#include <numbers>

// Simple test to verify C++23 features work
TEST(C23Features, NumbersPi) {
    constexpr auto pi = std::numbers::pi_v<double>;
    EXPECT_NEAR(pi, 3.14159265358979323846, 1e-10);
}

TEST(BasicMath, Addition) {
    EXPECT_EQ(2 + 2, 4);
    EXPECT_EQ(10 + 32, 42);
}

TEST(BasicMath, Multiplication) {
    EXPECT_EQ(3 * 7, 21);
    EXPECT_EQ(6 * 9, 54);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
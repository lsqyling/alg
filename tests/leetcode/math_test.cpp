#define main leetcode_math_original_main
#include "../../oj/leetcode/math.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_50_pow_x_n) {
    leetcode_50::Solution solution;
    CHECK_NEAR(solution.myPow(2.0, 10), 1024.0, 1e-9);
    CHECK_NEAR(solution.myPow(2.1, 3), 9.261, 1e-9);
    CHECK_NEAR(solution.myPow(2.0, -2), 0.25, 1e-9);
}

TEST_CASE(leetcode_66_plus_one) {
    [&] {
        std::vector<int> digits{1, 2, 3};
        auto result = leetcode_66::Solution{}.plusOne(digits);
        CHECK_EQ(result, (std::vector<int>{1, 2, 4}));
        CHECK_EQ(digits, (std::vector<int>{1, 2, 4}));
    }();
    [&] {
        std::vector<int> digits{4, 3, 2, 1};
        auto result = leetcode_66::Solution{}.plusOne(digits);
        CHECK_EQ(result, (std::vector<int>{4, 3, 2, 2}));
        CHECK_EQ(digits, (std::vector<int>{4, 3, 2, 2}));
    }();
    [&] {
        std::vector<int> digits{9};
        auto result = leetcode_66::Solution{}.plusOne(digits);
        CHECK_EQ(result, (std::vector<int>{1, 0}));
        CHECK_EQ(digits, (std::vector<int>{1, 0}));
    }();
}

TEST_CASE(leetcode_67_add_binary) {
    leetcode_67::Solution solution;
    CHECK_EQ(solution.addBinary("11", "1"), std::string("100"));
    CHECK_EQ(solution.addBinary("1010", "1011"), std::string("10101"));
}

TEST_CASE(leetcode_89_gray_code) {
    CHECK_EQ(leetcode_89::Solution{}.grayCode(2), (std::vector<int>{0, 1, 3, 2}));
    CHECK_EQ(leetcode_89::Solution{}.grayCode(1), (std::vector<int>{0, 1}));
}

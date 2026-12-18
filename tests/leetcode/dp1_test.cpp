#define main leetcode_dp1_original_main
#include "../../oj/leetcode/dp1.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_44_wildcard_matching) {
    leetcode_44::Solution solution;
    CHECK_FALSE(solution.isMatch("aa", "a"));
    CHECK_TRUE(solution.isMatch("aa", "*"));
    CHECK_FALSE(solution.isMatch("cb", "?a"));
}

TEST_CASE(leetcode_62_unique_paths) {
    leetcode_62::Solution solution;
    CHECK_EQ(solution.uniquePaths(3, 7), 28);
    CHECK_EQ(solution.uniquePaths(3, 2), 3);
}

TEST_CASE(leetcode_63_unique_paths_ii) {
    leetcode_63::Solution solution;
    std::vector<std::vector<int>> grid{{0, 0, 0}, {0, 1, 0}, {0, 0, 0}};
    CHECK_EQ(solution.uniquePathsWithObstacles(grid), 2);

    grid = {{0, 1}, {0, 0}};
    CHECK_EQ(solution.uniquePathsWithObstacles(grid), 1);
}

TEST_CASE(leetcode_70_climb_stairs) {
    leetcode_70::Solution solution;
    CHECK_EQ(solution.climbStairs(2), 2);
    CHECK_EQ(solution.climbStairs(3), 3);
}

TEST_CASE(leetcode_97_interleaving_string) {
    leetcode_97::Solution solution;
    CHECK_TRUE(solution.isInterleave("aabcc", "dbbca", "aadbbcbcac"));
    CHECK_FALSE(solution.isInterleave("aabcc", "dbbca", "aadbbbaccc"));
    CHECK_TRUE(solution.isInterleave("", "", ""));
}

TEST_CASE(leetcode_118_pascals_triangle) {
    leetcode_118::Solution solution;
    CHECK_EQ(solution.generate(5), (std::vector<std::vector<int>>{
                                       {1}, {1, 1}, {1, 2, 1}, {1, 3, 3, 1}, {1, 4, 6, 4, 1}}));
    CHECK_EQ(solution.generate(1), (std::vector<std::vector<int>>{{1}}));
    CHECK_EQ(solution.generate(0), (std::vector<std::vector<int>>{}));
}

TEST_CASE(leetcode_119_pascals_triangle_ii) {
    leetcode_119::Solution solution;
    CHECK_EQ(solution.getRow(3), (std::vector<int>{1, 3, 3, 1}));
    CHECK_EQ(solution.getRow(0), (std::vector<int>{1}));
    CHECK_EQ(solution.getRow(4), (std::vector<int>{1, 4, 6, 4, 1}));
}

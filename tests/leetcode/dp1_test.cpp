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

TEST_CASE(leetcode_120_triangle) {
    leetcode_120::Solution solution;
    std::vector<std::vector<int>> triangle{{2}, {3, 4}, {6, 5, 7}, {4, 1, 8, 3}};
    CHECK_EQ(solution.minimumTotal(triangle), 11);

    triangle = {{-10}};
    CHECK_EQ(solution.minimumTotal(triangle), -10);
}

TEST_CASE(leetcode_121_best_time_to_buy_and_sell_stock) {
    leetcode_121::Solution solution;
    std::vector<int> prices{7, 1, 5, 3, 6, 4};
    CHECK_EQ(solution.maxProfit(prices), 5);

    prices = {7, 6, 4, 3, 1};
    CHECK_EQ(solution.maxProfit(prices), 0);

    prices = {1};
    CHECK_EQ(solution.maxProfit(prices), 0);
}

TEST_CASE(leetcode_122_best_time_to_buy_and_sell_stock_ii) {
    leetcode_122::Solution solution;
    std::vector<int> prices{7, 1, 5, 3, 6, 4};
    CHECK_EQ(solution.maxProfit(prices), 7);

    prices = {1, 2, 3, 4, 5};
    CHECK_EQ(solution.maxProfit(prices), 4);

    prices = {7, 6, 4, 3, 1};
    CHECK_EQ(solution.maxProfit(prices), 0);
}

TEST_CASE(leetcode_123_best_time_to_buy_and_sell_stock_iii) {
    leetcode_123::Solution solution;
    std::vector<int> prices{3, 3, 5, 0, 0, 3, 1, 4};
    CHECK_EQ(solution.maxProfit(prices), 6);

    prices = {1, 2, 3, 4, 5};
    CHECK_EQ(solution.maxProfit(prices), 4);

    prices = {7, 6, 4, 3, 1};
    CHECK_EQ(solution.maxProfit(prices), 0);
}

TEST_CASE(leetcode_124_binary_tree_maximum_path_sum) {
    auto *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    CHECK_EQ(leetcode_124::Solution{}.maxPathSum(root), 6);

    root = new TreeNode(-10);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);
    CHECK_EQ(leetcode_124::Solution{}.maxPathSum(root), 42);

    CHECK_EQ(leetcode_124::Solution{}.maxPathSum(new TreeNode(-3)), -3);
}

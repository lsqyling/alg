#define main leetcode_arraylist_original_main
#include "../../oj/leetcode/arraylist.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_2208_halve_array) {
    std::vector<int> nums{5, 19, 8, 1};
    CHECK_EQ(leetcode_2208::Solution::halveArray(nums), 3);

    nums = {3, 8, 20};
    CHECK_EQ(leetcode_2208::Solution::halveArray(nums), 3);
}

TEST_CASE(leetcode_73_set_matrix_zeroes) {
    std::vector<std::vector<int>> matrix{{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
    leetcode_73::Solution{}.setZeroes(matrix);
    CHECK_EQ(matrix, (std::vector<std::vector<int>>{{1, 0, 1}, {0, 0, 0}, {1, 0, 1}}));

    matrix = {{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};
    leetcode_73::Solution{}.setZeroes(matrix);
    CHECK_EQ(matrix, (std::vector<std::vector<int>>{{0, 0, 0, 0}, {0, 4, 5, 0}, {0, 3, 1, 0}}));
}

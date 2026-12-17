#define main monotonicstack_original_main
#include "../../oj/leetcode/monotonicstack.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_84_largest_rectangle_in_histogram) {
    [&] {
        std::vector<int> heights{2, 1, 5, 6, 2, 3};
        CHECK_EQ(leetcode_84::Solution{}.largestRectangleArea(heights), 10);
    }();
    [&] {
        std::vector<int> heights{2, 4};
        CHECK_EQ(leetcode_84::Solution{}.largestRectangleArea(heights), 4);
    }();
}

TEST_CASE(leetcode_85_maximal_rectangle) {
    [&] {
        std::vector<std::vector<char>> matrix{
            {'1', '0', '1', '0', '0'}, {'1', '0', '1', '1', '1'}, {'1', '1', '1', '1', '1'}, {'1', '0', '0', '1', '0'}};
        CHECK_EQ(leetcode_85::Solution{}.maximalRectangle(matrix), 6);
    }();
    [&] {
        std::vector<std::vector<char>> matrix{{'0'}};
        CHECK_EQ(leetcode_85::Solution{}.maximalRectangle(matrix), 0);
    }();
    [&] {
        std::vector<std::vector<char>> matrix{{'1'}};
        CHECK_EQ(leetcode_85::Solution{}.maximalRectangle(matrix), 1);
    }();
}

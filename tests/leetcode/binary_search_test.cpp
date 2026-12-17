#define main leetcode_binary_search_original_main
#include "../../oj/leetcode/binary_search.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_33_search_in_rotated_sorted_array) {
    [&] {
        std::vector<int> nums{4, 5, 6, 7, 0, 1, 2};
        CHECK_EQ(leetcode_33::Solution{}.search(nums, 0), 4);
    }();
    [&] {
        std::vector<int> nums{4, 5, 6, 7, 0, 1, 2};
        CHECK_EQ(leetcode_33::Solution{}.search(nums, 3), -1);
    }();
    [&] {
        std::vector<int> nums{1};
        CHECK_EQ(leetcode_33::Solution{}.search(nums, 0), -1);
    }();
}

TEST_CASE(leetcode_34_find_first_and_last_position) {
    [&] {
        std::vector<int> nums{5, 7, 7, 8, 8, 10};
        auto actual = leetcode_34::Solution{}.searchRange(nums, 8);
        CHECK_EQ(actual, (std::vector<int>{3, 4}));
    }();
    [&] {
        std::vector<int> nums{5, 7, 7, 8, 8, 10};
        auto actual = leetcode_34::Solution{}.searchRange(nums, 6);
        CHECK_EQ(actual, (std::vector<int>{-1, -1}));
    }();
    [&] {
        std::vector<int> nums;
        auto actual = leetcode_34::Solution{}.searchRange(nums, 0);
        CHECK_EQ(actual, (std::vector<int>{-1, -1}));
    }();

    // Public helper methods of the same solution.
    std::vector<int> nums{5, 7, 7, 8, 8, 10};
    leetcode_34::Solution solution;
    CHECK_EQ(solution.find_left(nums, 8), 3);
    CHECK_EQ(solution.find_right(nums, 8), 4);
    CHECK_EQ(solution.find_left(nums, 6), -1);
    CHECK_EQ(solution.find_right(nums, 6), -1);
}

TEST_CASE(leetcode_35_search_insert_position) {
    std::vector<int> nums{1, 3, 5, 6};
    CHECK_EQ(leetcode_35::Solution{}.searchInsert(nums, 5), 2);
    CHECK_EQ(leetcode_35::Solution{}.searchInsert(nums, 2), 1);
    CHECK_EQ(leetcode_35::Solution{}.searchInsert(nums, 7), 4);
    CHECK_EQ(leetcode_35::Solution{}.searchInsert(nums, 0), 0);
}

TEST_CASE(leetcode_162_find_peak_element) {
    [&] {
        std::vector<int> nums{1, 2, 3, 1};
        CHECK_EQ(leetcode_162::Solution{}.findPeakElement(nums), 2);
    }();
    [&] {
        // The official statement accepts either peak index 1 or 5.
        std::vector<int> nums{1, 2, 1, 3, 5, 6, 4};
        const int peak = leetcode_162::Solution{}.findPeakElement(nums);
        CHECK_TRUE(peak == 1 || peak == 5);
    }();
}

TEST_CASE(leetcode_69_sqrt_x) {
    leetcode_69::Solution solution;
    CHECK_EQ(solution.mySqrt(4), 2);
    CHECK_EQ(solution.mySqrt(8), 2);

    CHECK_EQ(solution.sqrt_Newton(4), 2);
    CHECK_EQ(solution.sqrt_Newton(8), 2);
}

TEST_CASE(leetcode_74_search_2d_matrix) {
    [&] {
        std::vector<std::vector<int>> matrix{{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
        CHECK_TRUE(leetcode_74::Solution{}.searchMatrix(matrix, 3));
    }();
    [&] {
        std::vector<std::vector<int>> matrix{{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
        CHECK_FALSE(leetcode_74::Solution{}.searchMatrix(matrix, 13));
    }();
}

TEST_CASE(leetcode_81_search_in_rotated_sorted_array_ii) {
    [&] {
        std::vector<int> nums{2, 5, 6, 0, 0, 1, 2};
        CHECK_TRUE(leetcode_81::Solution{}.search(nums, 0));
    }();
    [&] {
        std::vector<int> nums{2, 5, 6, 0, 0, 1, 2};
        CHECK_FALSE(leetcode_81::Solution{}.search(nums, 3));
    }();
}

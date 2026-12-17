#define main leetcode_trietree_original_main
#include "../../oj/leetcode/trietree.cpp"
#undef main

#include "../test_framework.hpp"

#include <memory>

TEST_CASE(leetcode_421_maximum_xor) {
    // Solution owns a large static-sized trie; keep it off the stack.
    auto solution = std::make_unique<leetcode_421::Solution>();

    std::vector<int> nums{3, 10, 5, 25, 2, 8};
    CHECK_EQ(solution->findMaximumXOR(nums), 28);

    nums = {14, 70, 53, 83, 49, 91, 36, 80, 92, 51, 66, 70};
    CHECK_EQ(solution->findMaximumXOR(nums), 127);
}

TEST_CASE(leetcode_212_word_search_ii) {
    [&] {
        auto solution = std::make_unique<leetcode_212::Solution>();
        std::vector<std::vector<char>> board{
            {'o', 'a', 'a', 'n'}, {'e', 't', 'a', 'e'}, {'i', 'h', 'k', 'r'}, {'i', 'f', 'l', 'v'}};
        std::vector<std::string> words{"oath", "pea", "eat", "rain"};
        CHECK_EQ(testfw::sorted(solution->findWords(board, words)),
                 testfw::sorted(std::vector<std::string>{"eat", "oath"}));
    }();

    [&] {
        auto solution = std::make_unique<leetcode_212::Solution>();
        std::vector<std::vector<char>> board{{'a', 'b'}, {'c', 'd'}};
        std::vector<std::string> words{"abcb"};
        CHECK_EQ(solution->findWords(board, words), std::vector<std::string>{});
    }();
}

TEST_CASE(leetcode_303_range_sum_query) {
    std::vector<int> nums{-2, 0, 3, -5, 2, -1};
    leetcode_303::NumArray num_array(nums);
    CHECK_EQ(num_array.sumRange(0, 2), 1);
    CHECK_EQ(num_array.sumRange(2, 5), -1);
    CHECK_EQ(num_array.sumRange(0, 5), -3);
}

TEST_CASE(leetcode_560_subarray_sum_equals_k) {
    std::vector<int> nums{1, 1, 1};
    CHECK_EQ(leetcode_560::Solution::subarraySum(nums, 2), 2);

    nums = {1, 2, 3};
    CHECK_EQ(leetcode_560::Solution::subarraySum(nums, 3), 2);
}

TEST_CASE(leetcode_1124_longest_well_performing_interval) {
    std::vector<int> hours{9, 9, 6, 0, 6, 6, 9};
    CHECK_EQ(leetcode_1124::Solution::longestWPI(hours), 3);

    hours = {6, 6, 6};
    CHECK_EQ(leetcode_1124::Solution::longestWPI(hours), 0);
}

TEST_CASE(leetcode_1590_make_sum_divisible_by_p) {
    std::vector<int> nums{3, 1, 4, 2};
    CHECK_EQ(leetcode_1590::Solution::minSubarray(nums, 6), 1);

    nums = {6, 3, 5, 2};
    CHECK_EQ(leetcode_1590::Solution::minSubarray(nums, 9), 2);

    nums = {1, 2, 3};
    CHECK_EQ(leetcode_1590::Solution::minSubarray(nums, 3), 0);
}

TEST_CASE(leetcode_1371_longest_substring_with_even_vowels) {
    CHECK_EQ(leetcode_1371::Solution::findTheLongestSubstring("eleetminicoworoep"), 13);
    CHECK_EQ(leetcode_1371::Solution::findTheLongestSubstring("leetcodeisgreat"), 5);
    CHECK_EQ(leetcode_1371::Solution::findTheLongestSubstring("bcbcbc"), 6);
}

TEST_CASE(leetcode_1109_corporate_flight_bookings) {
    std::vector<std::vector<int>> bookings{{1, 2, 10}, {2, 3, 20}, {2, 5, 25}};
    CHECK_EQ(leetcode_1109::Solution::corpFlightBookings(bookings, 5), (std::vector<int>{10, 55, 45, 25, 25}));

    bookings = {{1, 2, 10}, {2, 2, 15}};
    CHECK_EQ(leetcode_1109::Solution::corpFlightBookings(bookings, 2), (std::vector<int>{10, 25}));
}

TEST_CASE(leetcode_304_range_sum_query_2d) {
    std::vector<std::vector<int>> matrix{
        {3, 0, 1, 4, 2}, {5, 6, 3, 2, 1}, {1, 2, 0, 1, 5}, {4, 1, 0, 1, 7}, {1, 0, 3, 0, 5}};
    leetcode_304::NumMatrix num_matrix(matrix);
    CHECK_EQ(num_matrix.sumRegion(2, 1, 4, 3), 8);
    CHECK_EQ(num_matrix.sumRegion(1, 1, 2, 2), 11);
    CHECK_EQ(num_matrix.sumRegion(1, 2, 2, 4), 12);
}

TEST_CASE(leetcode_1139_largest_1_bordered_square) {
    std::vector<std::vector<int>> grid{{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
    CHECK_EQ(leetcode_1139::Solution::largest1BorderedSquare(grid), 9);

    grid = {{1, 1, 0, 0}};
    CHECK_EQ(leetcode_1139::Solution::largest1BorderedSquare(grid), 1);
}

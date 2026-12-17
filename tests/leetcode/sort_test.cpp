#define main sort_original_main
#include "../../oj/leetcode/sort.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_912_sort_an_array) {
    [&] {
        std::vector<int> nums{5, 2, 3, 1};
        CHECK_EQ(leetcode_912::Solution{}.sortArray(nums), (std::vector<int>{1, 2, 3, 5}));
    }();
    [&] {
        std::vector<int> nums{5, 1, 1, 2, 0, 0};
        CHECK_EQ(leetcode_912::Solution{}.sortArray(nums), (std::vector<int>{0, 0, 1, 1, 2, 5}));
    }();
}

TEST_CASE(leetcode_493_reverse_pairs) {
    [&] {
        std::vector<int> nums{1, 3, 2, 3, 1};
        CHECK_EQ(leetcode_493::Solution{}.reversePairs(nums), 2);
    }();
    [&] {
        std::vector<int> nums{2, 4, 3, 5, 1};
        CHECK_EQ(leetcode_493::Solution{}.reversePairs(nums), 3);
    }();
}

TEST_CASE(leetcode_215_kth_largest_element_in_an_array) {
    [&] {
        std::vector<int> nums{3, 2, 1, 5, 6, 4};
        CHECK_EQ(leetcode_215::Solution::findKthLargest(nums, 2), 5);
    }();
    [&] {
        std::vector<int> nums{3, 2, 3, 1, 2, 4, 5, 5, 6};
        CHECK_EQ(leetcode_215::Solution::findKthLargest(nums, 4), 4);
    }();
}

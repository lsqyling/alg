#define main leetcode_doublepointers_original_main
#include "../../oj/leetcode/doublepointers.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_31_next_permutation) {
    [&] {
        std::vector<int> nums{1, 2, 3};
        leetcode_31::Solution{}.nextPermutation(nums);
        CHECK_EQ(nums, (std::vector<int>{1, 3, 2}));
    }();
    [&] {
        std::vector<int> nums{3, 2, 1};
        leetcode_31::Solution{}.nextPermutation(nums);
        CHECK_EQ(nums, (std::vector<int>{1, 2, 3}));
    }();
    [&] {
        std::vector<int> nums{1, 1, 5};
        leetcode_31::Solution{}.nextPermutation(nums);
        CHECK_EQ(nums, (std::vector<int>{1, 5, 1}));
    }();
}

TEST_CASE(leetcode_75_sort_colors) {
    [&] {
        std::vector<int> nums{2, 0, 2, 1, 1, 0};
        leetcode_75::Solution{}.sortColors(nums);
        CHECK_EQ(nums, (std::vector<int>{0, 0, 1, 1, 2, 2}));
    }();
    [&] {
        std::vector<int> nums{2, 0, 1};
        leetcode_75::Solution{}.sortColors(nums);
        CHECK_EQ(nums, (std::vector<int>{0, 1, 2}));
    }();
}

TEST_CASE(leetcode_80_remove_duplicates_ii) {
    [&] {
        std::vector<int> nums{1, 1, 1, 2, 2, 3};
        const int k = leetcode_80::Solution{}.removeDuplicates(nums);
        CHECK_EQ(k, 5);
        nums.resize(k);
        CHECK_EQ(nums, (std::vector<int>{1, 1, 2, 2, 3}));
    }();
    [&] {
        std::vector<int> nums{0, 0, 1, 1, 1, 1, 2, 3, 3};
        const int k = leetcode_80::Solution{}.removeDuplicates(nums);
        CHECK_EQ(k, 7);
        nums.resize(k);
        CHECK_EQ(nums, (std::vector<int>{0, 0, 1, 1, 2, 3, 3}));
    }();
}

TEST_CASE(leetcode_88_merge_sorted_array) {
    [&] {
        std::vector<int> nums1{1, 2, 3, 0, 0, 0};
        std::vector<int> nums2{2, 5, 6};
        leetcode_88::Solution{}.merge(nums1, 3, nums2, 3);
        CHECK_EQ(nums1, (std::vector<int>{1, 2, 2, 3, 5, 6}));
    }();
    [&] {
        std::vector<int> nums1{1};
        std::vector<int> nums2;
        leetcode_88::Solution{}.merge(nums1, 1, nums2, 0);
        CHECK_EQ(nums1, (std::vector<int>{1}));
    }();
    [&] {
        std::vector<int> nums1{0};
        std::vector<int> nums2{1};
        leetcode_88::Solution{}.merge(nums1, 0, nums2, 1);
        CHECK_EQ(nums1, (std::vector<int>{1}));
    }();
}

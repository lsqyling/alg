#define main sort1_original_main
#include "../../oj/leetcode/sort1.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_56_merge_intervals) {
    [&] {
        std::vector<std::vector<int>> intervals{{1, 3}, {2, 6}, {8, 10}, {15, 18}};
        CHECK_EQ(leetcode_56::Solution{}.merge(intervals), (std::vector<std::vector<int>>{{1, 6}, {8, 10}, {15, 18}}));
    }();
    [&] {
        std::vector<std::vector<int>> intervals{{1, 4}, {4, 5}};
        CHECK_EQ(leetcode_56::Solution{}.merge(intervals), (std::vector<std::vector<int>>{{1, 5}}));
    }();
    [&] {
        std::vector<std::vector<int>> intervals{{4, 7}, {1, 4}};
        CHECK_EQ(leetcode_56::Solution{}.merge(intervals), (std::vector<std::vector<int>>{{1, 7}}));
    }();
}

TEST_CASE(leetcode_57_insert_interval) {
    [&] {
        std::vector<std::vector<int>> intervals{{1, 3}, {6, 9}};
        std::vector<int> newInterval{2, 5};
        CHECK_EQ(leetcode_57::Solution{}.insert(intervals, newInterval),
                 (std::vector<std::vector<int>>{{1, 5}, {6, 9}}));
    }();
    [&] {
        std::vector<std::vector<int>> intervals{{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}};
        std::vector<int> newInterval{4, 8};
        CHECK_EQ(leetcode_57::Solution{}.insert(intervals, newInterval),
                 (std::vector<std::vector<int>>{{1, 2}, {3, 10}, {12, 16}}));
    }();
}

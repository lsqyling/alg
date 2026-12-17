#define main graph_original_main
#include "../../oj/leetcode/graph.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_210_course_schedule_ii) {
    [&] {
        std::vector<std::vector<int>> prerequisites{{1, 0}};
        auto order = leetcode_210::Solution{}.findOrder(2, prerequisites);
        CHECK_EQ(testfw::sorted(order), (std::vector<int>{0, 1}));
    }();
    [&] {
        std::vector<std::vector<int>> prerequisites{{1, 0}, {2, 0}, {3, 1}, {3, 2}};
        auto order = leetcode_210::Solution{}.findOrder(4, prerequisites);
        CHECK_EQ(testfw::sorted(order), testfw::sorted(std::vector<int>{0, 2, 1, 3}));
    }();
    [&] {
        std::vector<std::vector<int>> prerequisites;
        auto order = leetcode_210::Solution{}.findOrder(1, prerequisites);
        CHECK_EQ(order, (std::vector<int>{0}));
    }();
}

TEST_CASE(leetcode_936_stamping_the_sequence) {
    CHECK_EQ(leetcode_936::Solution::movesToStamp("abc", "ababc"), (std::vector<int>{0, 2}));
    CHECK_EQ(leetcode_936::Solution::movesToStamp("abca", "aabcaca"), (std::vector<int>{3, 0, 1}));
}

TEST_CASE(leetcode_851_loud_and_rich) {
    [&] {
        std::vector<std::vector<int>> richer{{1, 0}, {2, 1}, {3, 1}, {3, 7}, {4, 3}, {5, 3}, {6, 3}};
        std::vector<int> quiet{3, 2, 5, 4, 6, 1, 7, 0};
        CHECK_EQ(leetcode_851::Solution::loudAndRich(richer, quiet), (std::vector<int>{5, 5, 2, 5, 4, 5, 6, 7}));
    }();
    [&] {
        std::vector<std::vector<int>> richer;
        std::vector<int> quiet{0};
        CHECK_EQ(leetcode_851::Solution::loudAndRich(richer, quiet), (std::vector<int>{0}));
    }();
}

TEST_CASE(leetcode_2050_parallel_courses_iii) {
    [&] {
        std::vector<std::vector<int>> relations{{1, 3}, {2, 3}};
        std::vector<int> time{3, 2, 5};
        CHECK_EQ(leetcode_2050::Solution::minimumTime(3, relations, time), 8);
    }();
    [&] {
        std::vector<std::vector<int>> relations{{1, 5}, {2, 5}, {3, 5}, {3, 4}, {4, 5}};
        std::vector<int> time{1, 2, 3, 4, 5};
        CHECK_EQ(leetcode_2050::Solution::minimumTime(5, relations, time), 12);
    }();
}

TEST_CASE(leetcode_2127_maximum_employees_to_be_invited_to_a_meeting) {
    std::vector<int> favorite{2, 2, 1, 2};
    CHECK_EQ(leetcode_2127::Solution::maximumInvitations(favorite), 3);

    favorite = {1, 2, 0};
    CHECK_EQ(leetcode_2127::Solution::maximumInvitations(favorite), 3);

    favorite = {3, 0, 1, 4, 1};
    CHECK_EQ(leetcode_2127::Solution::maximumInvitations(favorite), 4);
}

TEST_CASE(leetcode_1162_as_far_from_land_as_possible) {
    [&] {
        std::vector<std::vector<int>> grid{{1, 0, 1}, {0, 0, 0}, {1, 0, 1}};
        CHECK_EQ(leetcode_1162::Solution::maxDistance(grid), 2);
    }();
    [&] {
        std::vector<std::vector<int>> grid{{1, 0, 0}, {0, 0, 0}, {0, 0, 0}};
        CHECK_EQ(leetcode_1162::Solution::maxDistance(grid), 4);
    }();
}

TEST_CASE(leetcode_691_stickers_to_spell_word) {
    [&] {
        std::vector<std::string> stickers{"with", "example", "science"};
        CHECK_EQ(leetcode_691::Solution{}.minStickers(stickers, "thehat"), 3);
    }();
    [&] {
        std::vector<std::string> stickers{"notice", "possible"};
        CHECK_EQ(leetcode_691::Solution{}.minStickers(stickers, "basicbasic"), -1);
    }();
}

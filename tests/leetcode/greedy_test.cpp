#define main leetcode_greedy_original_main
#include "../../oj/leetcode/greedy.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_179_largest_number) {
    leetcode_179::Solution solution;
    std::vector<int> nums{10, 2};
    CHECK_EQ(solution.largestNumber(nums), "210");

    nums = {3, 30, 34, 5, 9};
    CHECK_EQ(solution.largestNumber(nums), "9534330");
}

TEST_CASE(leetcode_1029_two_city_scheduling) {
    leetcode_1029::Solution solution;
    std::vector<std::vector<int>> costs{{10, 20}, {30, 200}, {400, 50}, {30, 20}};
    CHECK_EQ(solution.twoCitySchedCost(costs), 110);

    costs = {{259, 770}, {448, 54}, {926, 667}, {184, 139}, {840, 118}, {577, 469}};
    CHECK_EQ(solution.twoCitySchedCost(costs), 1859);

    costs = {{515, 563}, {451, 713}, {537, 709}, {343, 819}, {855, 779}, {457, 60}, {650, 359}, {631, 42}};
    CHECK_EQ(solution.twoCitySchedCost(costs), 3086);
}

TEST_CASE(leetcode_1553_min_days_to_eat_oranges) {
    CHECK_EQ(leetcode_1553::Solution{}.minDays(10), 4);
    CHECK_EQ(leetcode_1553::Solution{}.minDays(6), 3);
}

TEST_CASE(leetcode_630_course_schedule_iii) {
    leetcode_630::Solution solution;
    std::vector<std::vector<int>> courses{{100, 200}, {200, 1300}, {1000, 1250}, {2000, 3200}};
    CHECK_EQ(solution.scheduleCourse(courses), 3);

    courses = {{1, 2}};
    CHECK_EQ(solution.scheduleCourse(courses), 1);

    courses = {{3, 2}, {4, 3}};
    CHECK_EQ(solution.scheduleCourse(courses), 0);
}

TEST_CASE(leetcode_1167_connect_sticks) {
    leetcode_1167::Solution solution;
    std::vector<int> sticks{2, 4, 3};
    CHECK_EQ(solution.connectSticks(sticks), 14);

    sticks = {1, 8, 3, 5};
    CHECK_EQ(solution.connectSticks(sticks), 30);

    sticks = {5};
    CHECK_EQ(solution.connectSticks(sticks), 0);
}

TEST_CASE(leetcode_LCR_132_cutting_bamboo_ii) {
    leetcode_LCR_132::Solution solution;
    CHECK_EQ(solution.cuttingBamboo(12), 81);
    CHECK_EQ(solution.cuttingBamboo(2), 1);
    CHECK_EQ(solution.cuttingBamboo(10), 36);
    CHECK_EQ(solution.cuttingBamboo(120), 953271190);
    CHECK_EQ(leetcode_LCR_132::Solution::power(3, 4), 81);
}

TEST_CASE(leetcode_1353_max_events) {
    leetcode_1353::Solution solution;
    std::vector<std::vector<int>> events{{1, 2}, {2, 3}, {3, 4}};
    CHECK_EQ(solution.maxEvents(events), 3);

    events = {{1, 2}, {2, 3}, {3, 4}, {1, 2}};
    CHECK_EQ(solution.maxEvents(events), 4);
}

TEST_CASE(leetcode_502_ipo) {
    leetcode_502::Solution solution;
    std::vector<int> profits{1, 2, 3};
    std::vector<int> capital{0, 1, 1};
    CHECK_EQ(solution.findMaximizedCapital(2, 0, profits, capital), 4);

    profits = {1, 2, 3};
    capital = {0, 1, 2};
    CHECK_EQ(solution.findMaximizedCapital(3, 0, profits, capital), 6);
}

TEST_CASE(leetcode_581_find_unsorted_subarray) {
    leetcode_581::Solution solution;
    std::vector<int> nums{2, 6, 4, 8, 10, 9, 15};
    CHECK_EQ(solution.findUnsortedSubarray(nums), 5);

    nums = {1, 2, 3, 4};
    CHECK_EQ(solution.findUnsortedSubarray(nums), 0);

    nums = {1};
    CHECK_EQ(solution.findUnsortedSubarray(nums), 0);
}

TEST_CASE(leetcode_632_smallest_range) {
    // The namespace is named leetcode_623, but the implementation solves
    // LeetCode 632: Smallest Range Covering Elements from K Lists.
    leetcode_623::Solution solution;
    std::vector<std::vector<int>> nums{{4, 10, 15, 24, 26}, {0, 9, 12, 20}, {5, 18, 22, 30}};
    CHECK_EQ(solution.smallestRange(nums), (std::vector<int>{20, 24}));

    nums = {{1, 2, 3}, {1, 2, 3}, {1, 2, 3}};
    CHECK_EQ(solution.smallestRange(nums), (std::vector<int>{1, 1}));
}

TEST_CASE(leetcode_1675_minimum_deviation) {
    leetcode_1675::Solution solution;
    std::vector<int> nums{1, 2, 3, 4};
    CHECK_EQ(solution.minimumDeviation(nums), 1);

    nums = {4, 1, 5, 20, 3};
    CHECK_EQ(solution.minimumDeviation(nums), 3);

    nums = {2, 10, 8};
    CHECK_EQ(solution.minimumDeviation(nums), 3);
}

TEST_CASE(leetcode_781_rabbits_in_forest) {
    leetcode_781::Solution solution;
    std::vector<int> answers{1, 1, 2};
    CHECK_EQ(solution.numRabbits(answers), 5);

    answers = {10, 10, 10};
    CHECK_EQ(solution.numRabbits(answers), 11);
}

TEST_CASE(leetcode_2449_make_arrays_similar) {
    leetcode_2449::Solution solution;
    std::vector<int> nums{8, 12, 6};
    std::vector<int> target{2, 14, 10};
    CHECK_EQ(solution.makeSimilar(nums, target), 2LL);

    nums = {1, 2, 5};
    target = {4, 1, 3};
    CHECK_EQ(solution.makeSimilar(nums, target), 1LL);

    nums = {1, 1, 1, 1, 1};
    target = {1, 1, 1, 1, 1};
    CHECK_EQ(solution.makeSimilar(nums, target), 0LL);
}

TEST_CASE(leetcode_1121_divide_into_increasing_sequences) {
    leetcode_1121::Solution solution;
    std::vector<int> nums{1, 2, 2, 3, 3, 4, 4};
    CHECK_TRUE(solution.canDivideIntoSubsequences(nums, 3));

    nums = {5, 6, 6, 7, 8};
    CHECK_FALSE(solution.canDivideIntoSubsequences(nums, 3));
}

TEST_CASE(leetcode_871_min_refuel_stops) {
    leetcode_871::Solution solution;
    std::vector<std::vector<int>> stations;
    CHECK_EQ(solution.minRefuelStops(1, 1, stations), 0);

    stations = {{10, 100}};
    CHECK_EQ(solution.minRefuelStops(100, 1, stations), -1);

    stations = {{10, 60}, {20, 30}, {30, 30}, {60, 40}};
    CHECK_EQ(solution.minRefuelStops(100, 10, stations), 2);
}

TEST_CASE(leetcode_45_jump_game_ii) {
    leetcode_45::Solution solution;
    std::vector<int> nums{2, 3, 1, 1, 4};
    CHECK_EQ(solution.jump(nums), 2);

    nums = {2, 3, 0, 1, 4};
    CHECK_EQ(solution.jump(nums), 2);
}

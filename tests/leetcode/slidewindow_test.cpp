#define main slidewindow_original_main
#include "../../oj/leetcode/slidewindow.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_3_longest_substring_without_repeating_characters) {
    CHECK_EQ(leetcode_3::Solution::lengthOfLongestSubstring("abcabcbb"), 3);
    CHECK_EQ(leetcode_3::Solution::lengthOfLongestSubstring("bbbbb"), 1);
    CHECK_EQ(leetcode_3::Solution::lengthOfLongestSubstring("pwwkew"), 3);
}

TEST_CASE(leetcode_11_container_with_most_water) {
    std::vector<int> height{1, 8, 6, 2, 5, 4, 8, 3, 7};
    CHECK_EQ(leetcode_11::Solution::maxArea(height), 49);

    height = {1, 1};
    CHECK_EQ(leetcode_11::Solution::maxArea(height), 1);
}

TEST_CASE(leetcode_30_substring_with_concatenation_of_all_words) {
    std::vector<std::string> words{"foo", "bar"};
    CHECK_EQ(testfw::sorted(leetcode_30::Solution{}.findSubstring("barfoothefoobarman", words)),
             (std::vector<int>{0, 9}));

    words = {"word", "good", "best", "word"};
    CHECK_EQ(testfw::sorted(leetcode_30::Solution{}.findSubstring("wordgoodgoodgoodbestword", words)),
             (std::vector<int>{}));

    words = {"bar", "foo", "the"};
    CHECK_EQ(testfw::sorted(leetcode_30::Solution{}.findSubstring("barfoofoobarthefoobarman", words)),
             (std::vector<int>{6, 9, 12}));
}

TEST_CASE(leetcode_41_first_missing_positive) {
    std::vector<int> nums{1, 2, 0};
    CHECK_EQ(leetcode_41::Solution::firstMissingPositive(nums), 3);

    nums = {3, 4, -1, 1};
    CHECK_EQ(leetcode_41::Solution::firstMissingPositive(nums), 2);

    nums = {7, 8, 9, 11, 12};
    CHECK_EQ(leetcode_41::Solution::firstMissingPositive(nums), 1);
}

TEST_CASE(leetcode_42_trapping_rain_water) {
    std::vector<int> height{0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    CHECK_EQ(leetcode_42::Solution::trap(height), 6);
    height = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    CHECK_EQ(leetcode_42::Solution::trap_v(height), 6);

    height = {4, 2, 0, 3, 2, 5};
    CHECK_EQ(leetcode_42::Solution::trap(height), 9);
    height = {4, 2, 0, 3, 2, 5};
    CHECK_EQ(leetcode_42::Solution::trap_v(height), 9);
}

// The namespace is numbered 70, but the method implemented is LeetCode 76
// (Minimum Window Substring), so it is tested against that problem's
// official examples.
TEST_CASE(leetcode_76_min_window_substring_v2) {
    CHECK_EQ(leetcode_70::Solution::minWindow("ADOBECODEBANC", "ABC"), std::string("BANC"));
    CHECK_EQ(leetcode_70::Solution::minWindow("a", "a"), std::string("a"));
    CHECK_EQ(leetcode_70::Solution::minWindow("a", "aa"), std::string(""));
}

TEST_CASE(leetcode_76_minimum_window_substring) {
    CHECK_EQ(leetcode_76::Solution::minWindow("ADOBECODEBANC", "ABC"), std::string("BANC"));
    CHECK_EQ(leetcode_76::Solution::minWindow("a", "a"), std::string("a"));
    CHECK_EQ(leetcode_76::Solution::minWindow("a", "aa"), std::string(""));
}

TEST_CASE(leetcode_134_gas_station) {
    std::vector<int> gas{1, 2, 3, 4, 5};
    std::vector<int> cost{3, 4, 5, 1, 2};
    CHECK_EQ(leetcode_134::Solution::canCompleteCircuit(gas, cost), 3);

    gas = {2, 3, 4};
    cost = {3, 4, 3};
    CHECK_EQ(leetcode_134::Solution::canCompleteCircuit(gas, cost), -1);
}

TEST_CASE(leetcode_209_minimum_size_subarray_sum) {
    std::vector<int> nums{2, 3, 1, 2, 4, 3};
    CHECK_EQ(leetcode_209::Solution::minSubArrayLen(7, nums), 2);

    nums = {1, 4, 4};
    CHECK_EQ(leetcode_209::Solution::minSubArrayLen(4, nums), 1);

    nums = {1, 1, 1, 1, 1, 1, 1, 1};
    CHECK_EQ(leetcode_209::Solution::minSubArrayLen(11, nums), 0);
}

TEST_CASE(leetcode_287_find_the_duplicate_number) {
    std::vector<int> nums{1, 3, 4, 2, 2};
    CHECK_EQ(leetcode_287::Solution::findDuplicate(nums), 2);

    nums = {3, 1, 3, 4, 2};
    CHECK_EQ(leetcode_287::Solution::findDuplicate(nums), 3);
}

TEST_CASE(leetcode_395_longest_substring_with_at_least_k_repeating_characters) {
    CHECK_EQ(leetcode_395::Solution::longestSubstring("aaabb", 3), 3);
    CHECK_EQ(leetcode_395::Solution::longestSubstring("ababbc", 2), 5);
}

TEST_CASE(leetcode_410_split_array_largest_sum) {
    std::vector<int> nums{7, 2, 5, 10, 8};
    CHECK_EQ(leetcode_410::Solution::splitArray(nums, 2), 18);

    nums = {1, 2, 3, 4, 5};
    CHECK_EQ(leetcode_410::Solution::splitArray(nums, 2), 9);

    nums = {1, 4, 4};
    CHECK_EQ(leetcode_410::Solution::splitArray(nums, 3), 4);
}

TEST_CASE(leetcode_475_heaters) {
    std::vector<int> houses{1, 2, 3};
    std::vector<int> heaters{2};
    CHECK_EQ(leetcode_475::Solution::findRadius(houses, heaters), 1);

    houses = {1, 2, 3, 4};
    heaters = {1, 4};
    CHECK_EQ(leetcode_475::Solution::findRadius(houses, heaters), 1);

    houses = {1, 5};
    heaters = {2};
    CHECK_EQ(leetcode_475::Solution::findRadius(houses, heaters), 3);
}

TEST_CASE(leetcode_719_find_k_th_smallest_pair_distance) {
    std::vector<int> nums{1, 3, 1};
    CHECK_EQ(leetcode_719::Solution::smallestDistancePair(nums, 1), 0);

    nums = {1, 1, 1};
    CHECK_EQ(leetcode_719::Solution::smallestDistancePair(nums, 2), 0);

    nums = {1, 6, 1};
    CHECK_EQ(leetcode_719::Solution::smallestDistancePair(nums, 3), 5);
}

TEST_CASE(leetcode_875_koko_eating_bananas) {
    std::vector<int> piles{3, 6, 7, 11};
    CHECK_EQ(leetcode_875::Solution::minEatingSpeed(piles, 8), 4);

    piles = {30, 11, 23, 4, 20};
    CHECK_EQ(leetcode_875::Solution::minEatingSpeed(piles, 5), 30);

    piles = {30, 11, 23, 4, 20};
    CHECK_EQ(leetcode_875::Solution::minEatingSpeed(piles, 6), 23);
}

TEST_CASE(leetcode_881_boats_to_save_people) {
    std::vector<int> people{1, 2};
    CHECK_EQ(leetcode_881::Solution::numRescueBoats(people, 3), 1);

    people = {3, 2, 2, 1};
    CHECK_EQ(leetcode_881::Solution::numRescueBoats(people, 3), 3);

    people = {3, 5, 3, 4};
    CHECK_EQ(leetcode_881::Solution::numRescueBoats(people, 5), 4);
}

TEST_CASE(leetcode_922_sort_array_by_parity_ii) {
    // Any arrangement with even values at even indices and odd values at odd
    // indices is accepted; the statement lists [4,5,2,7] as the output and
    // [4,7,2,5], [2,5,4,7], [2,7,4,5] as other correct answers.
    std::vector<int> nums{4, 2, 5, 7};
    const std::vector<int> original = nums;
    const std::vector<int> result = leetcode_922::Solution::sortArrayByParityII(nums);
    CHECK_EQ(testfw::sorted(result), testfw::sorted(original));
    bool parity_ok = result.size() == original.size();
    for (std::size_t i = 0; i < result.size(); ++i)
        parity_ok = parity_ok && (result[i] % 2 == static_cast<int>(i % 2));
    CHECK_TRUE(parity_ok);

    nums = {2, 3};
    CHECK_EQ(leetcode_922::Solution::sortArrayByParityII(nums), (std::vector<int>{2, 3}));
}

TEST_CASE(leetcode_992_subarrays_with_k_different_integers) {
    std::vector<int> nums{1, 2, 1, 2, 3};
    CHECK_EQ(leetcode_992::Solution{}.subarraysWithKDistinct(nums, 2), 7);

    nums = {1, 2, 1, 3, 4};
    CHECK_EQ(leetcode_992::Solution{}.subarraysWithKDistinct(nums, 3), 3);
}

TEST_CASE(leetcode_1234_replace_the_substring_for_balanced_string) {
    CHECK_EQ(leetcode_1234::Solution::balancedString("QWER"), 0);
    CHECK_EQ(leetcode_1234::Solution::balancedString("QQWE"), 1);
    CHECK_EQ(leetcode_1234::Solution::balancedString("QQQW"), 2);
    CHECK_EQ(leetcode_1234::Solution::balancedString("QQQQ"), 3);
}

TEST_CASE(leetcode_2141_maximum_running_time_of_n_computers) {
    std::vector<int> batteries{3, 3, 3};
    CHECK_EQ(leetcode_2141::Solution::maxRunTime(2, batteries), 4);

    batteries = {1, 1, 1, 1};
    CHECK_EQ(leetcode_2141::Solution::maxRunTime(2, batteries), 2);
}

#define main recursiontracing_original_main
#include "../../oj/leetcode/recursiontracing.cpp"
#undef main

#include "../test_framework.hpp"

namespace {
std::vector<std::vector<int>> normalize_groups(std::vector<std::vector<int>> groups) {
    for (auto &group : groups)
        group = testfw::sorted(group);
    return testfw::sorted(groups);
}
}

TEST_CASE(leetcode_90_subsets_with_dup) {
    std::vector<int> nums{1, 2, 2};
    std::vector<std::vector<int>> expected{{}, {1}, {1, 2}, {1, 2, 2}, {2}, {2, 2}};
    CHECK_EQ(normalize_groups(leetcode_90::Solution{}.subsetsWithDup(nums)), normalize_groups(expected));

    nums = {0};
    expected = {{}, {0}};
    CHECK_EQ(normalize_groups(leetcode_90::Solution{}.subsetsWithDup(nums)), normalize_groups(expected));
}

TEST_CASE(leetcode_46_permutations) {
    std::vector<int> nums{1, 2, 3};
    std::vector<std::vector<int>> expected{{1, 2, 3}, {1, 3, 2}, {2, 1, 3}, {2, 3, 1}, {3, 1, 2}, {3, 2, 1}};
    CHECK_EQ(normalize_groups(leetcode_46::Solution{}.permute(nums)), normalize_groups(expected));

    nums = {0, 1};
    expected = {{0, 1}, {1, 0}};
    CHECK_EQ(normalize_groups(leetcode_46::Solution{}.permute(nums)), normalize_groups(expected));

    nums = {1};
    expected = {{1}};
    CHECK_EQ(normalize_groups(leetcode_46::Solution{}.permute(nums)), normalize_groups(expected));
}

TEST_CASE(leetcode_47_permutations_ii) {
    std::vector<int> nums{1, 1, 2};
    std::vector<std::vector<int>> expected{{1, 1, 2}, {1, 2, 1}, {2, 1, 1}};
    CHECK_EQ(normalize_groups(leetcode_47::Solution{}.permuteUnique(nums)), normalize_groups(expected));

    nums = {1, 2, 3};
    expected = {{1, 2, 3}, {1, 3, 2}, {2, 1, 3}, {2, 3, 1}, {3, 1, 2}, {3, 2, 1}};
    CHECK_EQ(normalize_groups(leetcode_47::Solution{}.permuteUnique(nums)), normalize_groups(expected));
}

TEST_CASE(leetcode_772_basic_calculator_iii) {
    CHECK_EQ(leetcode_772::Solution{}.calculate("1+1"), 2);
    CHECK_EQ(leetcode_772::Solution{}.calculate("6-4/2"), 4);
    CHECK_EQ(leetcode_772::Solution{}.calculate("2*(5+5*2)/3+(6/2+8)"), 21);
}

TEST_CASE(leetcode_394_decode_string) {
    CHECK_EQ(leetcode_394::Solution{}.decodeString("3[a]2[bc]"), std::string("aaabcbc"));
    CHECK_EQ(leetcode_394::Solution{}.decodeString("3[a2[c]]"), std::string("accaccacc"));
    CHECK_EQ(leetcode_394::Solution{}.decodeString("2[abc]3[cd]ef"), std::string("abcabccdcdcdef"));
}

TEST_CASE(leetcode_726_number_of_atoms) {
    leetcode_726::Solution solution;
    CHECK_EQ(solution.countOfAtoms("H2O"), std::string("H2O"));
    CHECK_EQ(solution.countOfAtoms("Mg(OH)2"), std::string("H2MgO2"));
    CHECK_EQ(solution.countOfAtoms("K4(ON(SO3)2)2"), std::string("K4N2O14S4"));
}

TEST_CASE(leetcode_878_nth_magical_number) {
    leetcode_878::Solution solution;
    CHECK_EQ(solution.nthMagicalNumber(1, 2, 3), 2);
    CHECK_EQ(solution.nthMagicalNumber(4, 2, 3), 6);
    CHECK_EQ(solution.lcm(2, 3), 6L);
    CHECK_EQ(solution.gcd(2, 3), 1L);
}

TEST_CASE(leetcode_906_super_palindromes) {
    leetcode_906::Solution solution;
    CHECK_EQ(solution.superpalindromesInRange("4", "1000"), 4);
    CHECK_EQ(solution.superpalindromesInRange("1", "2"), 1);
    CHECK_TRUE(leetcode_906::Solution::is_palindrome(121));
    CHECK_TRUE(leetcode_906::Solution::is_palindrome(676));
    CHECK_FALSE(leetcode_906::Solution::is_palindrome(26));
}

TEST_CASE(leetcode_9_palindrome_number) {
    CHECK_TRUE(leetcode_9::Solution::isPalindrome(121));
    CHECK_FALSE(leetcode_9::Solution::isPalindrome(-121));
    CHECK_FALSE(leetcode_9::Solution::isPalindrome(10));
}

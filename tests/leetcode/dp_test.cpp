#define main leetcode_dp_original_main
#include "../../oj/leetcode/dp.cpp"
#undef main

#include "../test_framework.hpp"

// dp.cpp contains 35 leetcode_* solution namespaces.  Each TEST_CASE below
// uses the examples from the corresponding official LeetCode statement.
// Where a namespace provides several complete solution variants (for
// example static/non-static or memoized/iterative), all of them are checked
// against the same official examples.

TEST_CASE(leetcode_509_fibonacci_number) {
    CHECK_EQ(fib::leetcode_509::Solution::fib(2), 1);
    CHECK_EQ(fib::leetcode_509::Solution::fib(3), 2);
    CHECK_EQ(fib::leetcode_509::Solution::fib(4), 3);
    CHECK_EQ(fib::leetcode_509::Solution::fib(0), 0);
    CHECK_EQ(fib::leetcode_509::Solution::fib(1), 1);
}

TEST_CASE(leetcode_983_minimum_cost_for_tickets) {
    [&] {
        std::vector<int> days{1, 4, 6, 7, 8, 20};
        std::vector<int> costs{2, 7, 15};
        CHECK_EQ(leetcode_983::Solution::mincostTickets(days, costs), 11);
    }();
    [&] {
        std::vector<int> days{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 30, 31};
        std::vector<int> costs{2, 7, 15};
        CHECK_EQ(leetcode_983::Solution::mincostTickets(days, costs), 17);
    }();
    [&] {
        std::vector<int> days{1, 4, 6, 7, 8, 20};
        std::vector<int> costs{2, 7, 15};
        leetcode_983::Solution so;
        CHECK_EQ(so.mincostTickets_v(days, costs), 11);
        std::vector<int> dp(days.size(), std::numeric_limits<int>::max());
        CHECK_EQ(so.bf_v(days, costs, 0, dp), 11);
        CHECK_EQ(so.brute_force(days, costs, 0), 11);
    }();
    [&] {
        std::vector<int> days{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 30, 31};
        std::vector<int> costs{2, 7, 15};
        leetcode_983::Solution so;
        CHECK_EQ(so.mincostTickets_v(days, costs), 17);
        CHECK_EQ(so.brute_force(days, costs, 0), 17);
    }();
}

TEST_CASE(leetcode_91_decode_ways) {
    auto check = [](const std::string &s, int expected) {
        leetcode_91::Solution so;
        CHECK_EQ(so.numDecodings(s), expected);
        CHECK_EQ(leetcode_91::Solution::numDecodings_(s), expected);
        CHECK_EQ(so.bf(s, 0), expected);
        std::vector<int> dp(s.size() + 1, -1);
        CHECK_EQ(so.bf_v(s, 0, dp), expected);
    };

    check("12", 2);
    check("226", 3);
    check("06", 0);
}

TEST_CASE(leetcode_639_decode_ways_ii) {
    auto check = [](const std::string &s, int expected) {
        CHECK_EQ(leetcode_639::Solution::numDecodings(s), expected);
        leetcode_639::Solution so;
        CHECK_EQ(so.bf(s, 0), expected);
    };

    check("*", 9);
    check("1*", 18);
    check("2*", 15);
}

TEST_CASE(leetcode_264_ugly_number_ii) {
    CHECK_EQ(leetcode_264::Solution::nthUglyNumber(10), 12);
    CHECK_EQ(leetcode_264::Solution::nthUglyNumber(1), 1);
}

TEST_CASE(leetcode_32_longest_valid_parentheses) {
    CHECK_EQ(leetcode_32::Solution::longestValidParentheses("(()"), 2);
    CHECK_EQ(leetcode_32::Solution::longestValidParentheses(")()())"), 4);
    CHECK_EQ(leetcode_32::Solution::longestValidParentheses(""), 0);
}

// Note: namespace leetcode_476 actually implements problem 467
// (Unique Substrings in Wraparound String), so the official examples for 467
// are used.
TEST_CASE(leetcode_467_unique_substrings_in_wraparound_string) {
    CHECK_EQ(leetcode_476::Solution::findSubstringInWraproundString("a"), 1);
    CHECK_EQ(leetcode_476::Solution::findSubstringInWraproundString("cac"), 2);
    CHECK_EQ(leetcode_476::Solution::findSubstringInWraproundString("zab"), 6);
}

TEST_CASE(leetcode_940_distinct_subsequences_ii) {
    CHECK_EQ(leetcode_940::Solution::distinctSubseqII("abc"), 7);
    CHECK_EQ(leetcode_940::Solution::distinctSubseqII("aba"), 6);
    CHECK_EQ(leetcode_940::Solution::distinctSubseqII("aaa"), 3);
}

TEST_CASE(leetcode_64_minimum_path_sum) {
    auto example1 = []() { return std::vector<std::vector<int>>{{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}; };
    auto example2 = []() { return std::vector<std::vector<int>>{{1, 2, 3}, {4, 5, 6}}; };

    [&] {
        auto grid = example1();
        CHECK_EQ(leetcode_64::Solution::minPathSum(grid), 7);
    }();
    [&] {
        auto grid = example1();
        CHECK_EQ(leetcode_64::Solution::minPathSum_v1(grid), 7);
    }();
    [&] {
        auto grid = example1();
        leetcode_64::Solution so;
        CHECK_EQ(so.minPathSum_v(grid), 7);
        CHECK_EQ(so.bf(grid, 2, 2), 7);
    }();
    [&] {
        auto grid = example2();
        CHECK_EQ(leetcode_64::Solution::minPathSum(grid), 12);
    }();
    [&] {
        auto grid = example2();
        CHECK_EQ(leetcode_64::Solution::minPathSum_v1(grid), 12);
    }();
    [&] {
        auto grid = example2();
        leetcode_64::Solution so;
        CHECK_EQ(so.minPathSum_v(grid), 12);
        CHECK_EQ(so.bf(grid, 1, 2), 12);
    }();
}

TEST_CASE(leetcode_79_word_search) {
    auto makeBoard = []() {
        return std::vector<std::vector<char>>{{'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}};
    };

    [&] {
        auto board = makeBoard();
        CHECK_TRUE(leetcode_79::Solution{}.exist(board, "ABCCED"));
    }();
    [&] {
        auto board = makeBoard();
        CHECK_TRUE(leetcode_79::Solution{}.exist(board, "SEE"));
    }();
    [&] {
        auto board = makeBoard();
        CHECK_FALSE(leetcode_79::Solution{}.exist(board, "ABCB"));
    }();
    [&] {
        auto board = makeBoard();
        CHECK_TRUE(leetcode_79::Solution{}.bf(board, "ABCCED", 0, 0, 0));
    }();
}

TEST_CASE(leetcode_1143_longest_common_subsequence) {
    CHECK_EQ(leetcode_1143::Solution::longestCommonSubsequence("abcde", "ace"), 3);
    CHECK_EQ(leetcode_1143::Solution::longestCommonSubsequence("abc", "abc"), 3);
    CHECK_EQ(leetcode_1143::Solution::longestCommonSubsequence("abc", "def"), 0);

    CHECK_EQ(leetcode_1143::Solution::longestCommonSubsequence_("abcde", "ace"), 3);
    CHECK_EQ(leetcode_1143::Solution::longestCommonSubsequence_("abc", "abc"), 3);
    CHECK_EQ(leetcode_1143::Solution::longestCommonSubsequence_("abc", "def"), 0);

    leetcode_1143::Solution so;
    CHECK_EQ(so.bf("abcde", "ace", 5, 3), 3);
    CHECK_EQ(so.bf("abc", "abc", 3, 3), 3);
    CHECK_EQ(so.bf("abc", "def", 3, 3), 0);
}

TEST_CASE(leetcode_516_longest_palindromic_subsequence) {
    CHECK_EQ(leetcode_516::Solution::longestPalindromeSubseq("bbbab"), 4);
    CHECK_EQ(leetcode_516::Solution::longestPalindromeSubseq("cbbd"), 2);

    leetcode_516::Solution so;
    CHECK_EQ(so.bf("bbbab", 0, 4), 4);
    CHECK_EQ(so.bf("cbbd", 0, 3), 2);
}

TEST_CASE(leetcode_329_longest_increasing_path_in_a_matrix) {
    [&] {
        std::vector<std::vector<int>> matrix{{9, 9, 4}, {6, 6, 8}, {2, 1, 1}};
        CHECK_EQ(leetcode_329::Solution{}.longestIncreasingPath(matrix), 4);
    }();
    [&] {
        std::vector<std::vector<int>> matrix{{3, 4, 5}, {3, 2, 6}, {2, 2, 1}};
        CHECK_EQ(leetcode_329::Solution{}.longestIncreasingPath(matrix), 4);
    }();
    [&] {
        std::vector<std::vector<int>> matrix{{1}};
        CHECK_EQ(leetcode_329::Solution{}.longestIncreasingPath(matrix), 1);
    }();
}

TEST_CASE(leetcode_115_distinct_subsequences) {
    CHECK_EQ(leetcode_115::Solution::numDistinct("rabbbit", "rabbit"), 3);
    CHECK_EQ(leetcode_115::Solution::numDistinct("babgbag", "bag"), 5);
    CHECK_EQ(leetcode_115::Solution::numDistinct_("rabbbit", "rabbit"), 3);
    CHECK_EQ(leetcode_115::Solution::numDistinct_("babgbag", "bag"), 5);
}

TEST_CASE(leetcode_72_edit_distance) {
    leetcode_72::Solution so;
    CHECK_EQ(so.minDistance("horse", "ros"), 3);
    CHECK_EQ(so.minDistance("intention", "execution"), 5);

    CHECK_EQ(so.md_common("horse", "ros", 1, 1, 1), 3);
    CHECK_EQ(so.md_common("intention", "execution", 1, 1, 1), 5);
}

TEST_CASE(leetcode_97_interleaving_string) {
    CHECK_TRUE(leetcode_97::Solution::isInterleave("aabcc", "dbbca", "aadbbcbcac"));
    CHECK_FALSE(leetcode_97::Solution::isInterleave("aabcc", "dbbca", "aadbbbaccc"));
    CHECK_TRUE(leetcode_97::Solution::isInterleave("", "", ""));
}

TEST_CASE(leetcode_474_ones_and_zeroes) {
    auto check = [](std::vector<std::string> strs, int m, int n, int expected) {
        CHECK_EQ(leetcode_474::Solution::findMaxForm(strs, m, n), expected);
        leetcode_474::Solution so;
        CHECK_EQ(so.bf(strs, 0, m, n), expected);
    };

    check({"10", "0001", "111001", "1", "0"}, 5, 3, 4);
    check({"10", "0", "1"}, 1, 1, 2);
}

TEST_CASE(leetcode_879_profitable_schemes) {
    auto check = [](int n, int minProfit, std::vector<int> group, std::vector<int> profit, int expected) {
        CHECK_EQ(leetcode_879::Solution::profitableSchemes(n, minProfit, group, profit), expected);
        leetcode_879::Solution so;
        CHECK_EQ(so.bf(group, profit, 0, n, minProfit), expected);
    };

    check(5, 3, {2, 2}, {2, 3}, 2);
    check(10, 5, {2, 3, 5}, {6, 7, 8}, 7);
}

TEST_CASE(leetcode_688_knight_probability_in_chessboard) {
    leetcode_688::Solution so;
    CHECK_NEAR(so.knightProbability(3, 2, 0, 0), 0.0625, 1e-9);
    CHECK_NEAR(so.knightProbability(1, 0, 0, 0), 1.0, 1e-9);
}

TEST_CASE(leetcode_2435_paths_in_matrix_whose_sum_is_divisible_by_k) {
    [&] {
        std::vector<std::vector<int>> grid{{5, 2, 4}, {3, 0, 5}, {0, 7, 2}};
        CHECK_EQ(leetcode_2435::Solution::numberOfPaths(grid, 3), 2);
    }();
    [&] {
        std::vector<std::vector<int>> grid{{0, 0}};
        CHECK_EQ(leetcode_2435::Solution::numberOfPaths(grid, 5), 1);
    }();
    [&] {
        std::vector<std::vector<int>> grid{{7, 3, 4, 9}, {2, 3, 6, 2}, {2, 3, 7, 0}};
        CHECK_EQ(leetcode_2435::Solution::numberOfPaths(grid, 1), 10);
    }();
}

TEST_CASE(leetcode_87_scramble_string) {
    CHECK_TRUE(leetcode_87::Solution::isScramble("great", "rgeat"));
    CHECK_FALSE(leetcode_87::Solution::isScramble("abcde", "caebd"));
    CHECK_TRUE(leetcode_87::Solution::isScramble("a", "a"));
}

TEST_CASE(leetcode_53_maximum_subarray) {
    [&] {
        std::vector<int> nums{-2, 1, -3, 4, -1, 2, 1, -5, 4};
        CHECK_EQ(leetcode_53::Solution::maxSubArray(nums), 6);
        auto result = leetcode_53::Solution::extra(nums);
        CHECK_EQ(result.sum, 6);
        CHECK_EQ(result.left, 3);
        CHECK_EQ(result.right, 6);
    }();
    [&] {
        std::vector<int> nums{1};
        CHECK_EQ(leetcode_53::Solution::maxSubArray(nums), 1);
        auto result = leetcode_53::Solution::extra(nums);
        CHECK_EQ(result.sum, 1);
        CHECK_EQ(result.left, 0);
        CHECK_EQ(result.right, 0);
    }();
    [&] {
        std::vector<int> nums{5, 4, -1, 7, 8};
        CHECK_EQ(leetcode_53::Solution::maxSubArray(nums), 23);
        auto result = leetcode_53::Solution::extra(nums);
        CHECK_EQ(result.sum, 23);
    }();
}

TEST_CASE(leetcode_198_house_robber) {
    [&] {
        std::vector<int> nums{1, 2, 3, 1};
        CHECK_EQ(leetcode_198::Solution::rob(nums), 4);
    }();
    [&] {
        std::vector<int> nums{2, 7, 9, 3, 1};
        CHECK_EQ(leetcode_198::Solution::rob(nums), 12);
    }();
}

TEST_CASE(leetcode_918_maximum_sum_circular_subarray) {
    [&] {
        std::vector<int> nums{1, -2, 3, -2};
        CHECK_EQ(leetcode_918::Solution::maxSubarraySumCircular(nums), 3);
    }();
    [&] {
        std::vector<int> nums{5, -3, 5};
        CHECK_EQ(leetcode_918::Solution::maxSubarraySumCircular(nums), 10);
    }();
    [&] {
        std::vector<int> nums{-3, -2, -3};
        CHECK_EQ(leetcode_918::Solution::maxSubarraySumCircular(nums), -2);
    }();
}

TEST_CASE(leetcode_213_house_robber_ii) {
    [&] {
        std::vector<int> nums{2, 3, 2};
        CHECK_EQ(leetcode_213::Solution::rob(nums), 3);
    }();
    [&] {
        std::vector<int> nums{1, 2, 3, 1};
        CHECK_EQ(leetcode_213::Solution::rob(nums), 4);
    }();
}

TEST_CASE(leetcode_2560_house_robber_iv) {
    [&] {
        std::vector<int> nums{2, 3, 5, 9};
        CHECK_EQ(leetcode_2560::Solution::minCapability(nums, 2), 5);
    }();
    [&] {
        std::vector<int> nums{2, 7, 9, 3, 1};
        CHECK_EQ(leetcode_2560::Solution::minCapability(nums, 2), 2);
    }();
}

// Namespace leetcode_1724 implements LCCI 17.24 (Max Submatrix).
TEST_CASE(leetcode_1724_max_submatrix) {
    std::vector<std::vector<int>> matrix{{-1, 0}, {0, -1}};
    CHECK_EQ(leetcode_1724::Solution::getMaxMatrix(matrix), (std::vector<int>{0, 1, 0, 1}));
}

TEST_CASE(leetcode_152_maximum_product_subarray) {
    [&] {
        std::vector<int> nums{2, 3, -2, 4};
        CHECK_EQ(leetcode_152::Solution::maxProduct(nums), 6);
    }();
    [&] {
        std::vector<int> nums{-2, 0, -1};
        CHECK_EQ(leetcode_152::Solution::maxProduct(nums), 0);
    }();
}

TEST_CASE(leetcode_689_maximum_sum_of_3_non_overlapping_subarrays) {
    [&] {
        std::vector<int> nums{1, 2, 1, 2, 6, 7, 5, 1};
        CHECK_EQ(leetcode_689::Solution::maxSumOfThreeSubarrays(nums, 2), (std::vector<int>{0, 3, 5}));
    }();
    [&] {
        std::vector<int> nums{1, 2, 1, 2, 1, 2, 1, 2, 1};
        CHECK_EQ(leetcode_689::Solution::maxSumOfThreeSubarrays(nums, 2), (std::vector<int>{0, 2, 4}));
    }();
}

TEST_CASE(leetcode_300_longest_increasing_subsequence) {
    auto check = [](std::vector<int> nums, int expected) {
        CHECK_EQ(leetcode_300::Solution::lengthOfLIS(nums), expected);
        CHECK_EQ(leetcode_300::Solution::lengthOfLIS1(nums), expected);
    };

    check({10, 9, 2, 5, 3, 7, 101, 18}, 4);
    check({0, 1, 0, 3, 2, 3}, 4);
    check({7, 7, 7, 7, 7, 7, 7}, 1);
}

TEST_CASE(leetcode_354_russian_doll_envelopes) {
    [&] {
        std::vector<std::vector<int>> envelopes{{5, 4}, {6, 4}, {6, 7}, {2, 3}};
        CHECK_EQ(leetcode_354::Solution{}.maxEnvelopes(envelopes), 3);
    }();
    [&] {
        std::vector<std::vector<int>> envelopes{{1, 1}, {1, 1}, {1, 1}};
        CHECK_EQ(leetcode_354::Solution{}.maxEnvelopes(envelopes), 1);
    }();
}

TEST_CASE(leetcode_2111_minimum_operations_to_make_the_array_k_increasing) {
    auto check = [](std::vector<int> arr, int k, int expected) {
        CHECK_EQ(leetcode_2111::Solution::kIncreasing(arr, k), expected);
        leetcode_2111::Solution so;
        CHECK_EQ(so.kIncreasing1(arr, k), expected);
    };

    check({5, 4, 3, 2, 1}, 1, 4);
    check({4, 1, 5, 2, 6, 2}, 2, 0);
    check({4, 1, 5, 2, 6, 2}, 3, 2);
}

TEST_CASE(leetcode_646_maximum_length_of_pair_chain) {
    [&] {
        std::vector<std::vector<int>> pairs{{1, 2}, {2, 3}, {3, 4}};
        CHECK_EQ(leetcode_646::Solution{}.findLongestChain(pairs), 2);
    }();
    [&] {
        std::vector<std::vector<int>> pairs{{1, 2}, {7, 8}, {4, 5}};
        CHECK_EQ(leetcode_646::Solution{}.findLongestChain(pairs), 3);
    }();
}

TEST_CASE(leetcode_494_target_sum) {
    [&] {
        std::vector<int> nums{1, 1, 1, 1, 1};
        leetcode_494::Solution so;
        CHECK_EQ(so.findTargetSumWays(nums, 3), 5);
    }();
    [&] {
        std::vector<int> nums{1};
        leetcode_494::Solution so;
        CHECK_EQ(so.findTargetSumWays(nums, 1), 1);
    }();
}

TEST_CASE(leetcode_1049_last_stone_weight_ii) {
    [&] {
        std::vector<int> stones{2, 7, 4, 1, 8, 1};
        CHECK_EQ(leetcode_1049::Solution::lastStoneWeightII(stones), 1);
    }();
    [&] {
        std::vector<int> stones{31, 26, 33, 21, 40};
        CHECK_EQ(leetcode_1049::Solution::lastStoneWeightII(stones), 5);
    }();
}

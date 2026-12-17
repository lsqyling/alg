#define main leetcode_backtrack_original_main
#include "../../oj/leetcode/backtrack.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_37_sudoku_solver) {
    std::vector<std::vector<char>> board = {
        {'5', '3', '.', '.', '7', '.', '.', '.', '.'}, {'6', '.', '.', '1', '9', '5', '.', '.', '.'},
        {'.', '9', '8', '.', '.', '.', '.', '6', '.'}, {'8', '.', '.', '.', '6', '.', '.', '.', '3'},
        {'4', '.', '.', '8', '.', '3', '.', '.', '1'}, {'7', '.', '.', '.', '2', '.', '.', '.', '6'},
        {'.', '6', '.', '.', '.', '.', '2', '8', '.'}, {'.', '.', '.', '4', '1', '9', '.', '.', '5'},
        {'.', '.', '.', '.', '8', '.', '.', '7', '9'}};
    const std::vector<std::vector<char>> expected = {
        {'5', '3', '4', '6', '7', '8', '9', '1', '2'}, {'6', '7', '2', '1', '9', '5', '3', '4', '8'},
        {'1', '9', '8', '3', '4', '2', '5', '6', '7'}, {'8', '5', '9', '7', '6', '1', '4', '2', '3'},
        {'4', '2', '6', '8', '5', '3', '7', '9', '1'}, {'7', '1', '3', '9', '2', '4', '8', '5', '6'},
        {'9', '6', '1', '5', '3', '7', '2', '8', '4'}, {'2', '8', '7', '4', '1', '9', '6', '3', '5'},
        {'3', '4', '5', '2', '8', '6', '1', '7', '9'}};

    leetcode_37::Solution{}.solveSudoku(board);
    CHECK_EQ(board, expected);
}

TEST_CASE(leetcode_39_combination_sum) {
    [&] {
        std::vector<int> candidates{2, 3, 6, 7};
        auto actual = leetcode_39::Solution{}.combinationSum(candidates, 7);
        CHECK_EQ(testfw::sorted(actual), testfw::sorted(std::vector<std::vector<int>>{{2, 2, 3}, {7}}));
    }();
    [&] {
        std::vector<int> candidates{2, 3, 5};
        auto actual = leetcode_39::Solution{}.combinationSum(candidates, 8);
        CHECK_EQ(testfw::sorted(actual),
                 testfw::sorted(std::vector<std::vector<int>>{{2, 2, 2, 2}, {2, 3, 3}, {3, 5}}));
    }();
    [&] {
        std::vector<int> candidates{2};
        auto actual = leetcode_39::Solution{}.combinationSum(candidates, 1);
        CHECK_EQ(testfw::sorted(actual), std::vector<std::vector<int>>{});
    }();
}

TEST_CASE(leetcode_40_combination_sum_ii) {
    [&] {
        std::vector<int> candidates{10, 1, 2, 7, 6, 1, 5};
        auto actual = leetcode_40::Solution{}.combinationSum2(candidates, 8);
        CHECK_EQ(testfw::sorted(actual),
                 testfw::sorted(std::vector<std::vector<int>>{{1, 1, 6}, {1, 2, 5}, {1, 7}, {2, 6}}));
    }();
    [&] {
        std::vector<int> candidates{2, 5, 2, 1, 2};
        auto actual = leetcode_40::Solution{}.combinationSum2(candidates, 5);
        CHECK_EQ(testfw::sorted(actual), testfw::sorted(std::vector<std::vector<int>>{{1, 2, 2}, {5}}));
    }();
}

TEST_CASE(leetcode_51_n_queens) {
    [&] {
        auto actual = leetcode_51::Solution{}.solveNQueens(4);
        CHECK_EQ(testfw::sorted(actual), testfw::sorted(std::vector<std::vector<std::string>>{
                                             {".Q..", "...Q", "Q...", "..Q."}, {"..Q.", "Q...", "...Q", ".Q.."}}));
    }();
    [&] {
        auto actual = leetcode_51::Solution{}.solveNQueens(1);
        CHECK_EQ(testfw::sorted(actual), testfw::sorted(std::vector<std::vector<std::string>>{{"Q"}}));
    }();
}

TEST_CASE(leetcode_52_n_queens_ii) {
    CHECK_EQ(leetcode_52::Solution{}.totalNQueens(4), 2);
    CHECK_EQ(leetcode_52::Solution{}.totalNQueens(1), 1);
}

TEST_CASE(leetcode_77_combinations) {
    [&] {
        auto actual = leetcode_77::Solution{}.combine(4, 2);
        CHECK_EQ(testfw::sorted(actual),
                 testfw::sorted(std::vector<std::vector<int>>{{1, 2}, {1, 3}, {1, 4}, {2, 3}, {2, 4}, {3, 4}}));
    }();
    [&] {
        auto actual = leetcode_77::Solution{}.combine(1, 1);
        CHECK_EQ(testfw::sorted(actual), testfw::sorted(std::vector<std::vector<int>>{{1}}));
    }();
}

TEST_CASE(leetcode_78_subsets) {
    [&] {
        std::vector<int> nums{1, 2, 3};
        const auto expected =
            testfw::sorted(std::vector<std::vector<int>>{{}, {1}, {2}, {3}, {1, 2}, {1, 3}, {2, 3}, {1, 2, 3}});
        CHECK_EQ(testfw::sorted(leetcode_78::Solution{}.subsets(nums)), expected);
        CHECK_EQ(testfw::sorted(leetcode_78::Solution{}.subsets_binary_enumeration(nums)), expected);
    }();
    [&] {
        std::vector<int> nums{0};
        const auto expected = testfw::sorted(std::vector<std::vector<int>>{{}, {0}});
        CHECK_EQ(testfw::sorted(leetcode_78::Solution{}.subsets(nums)), expected);
        CHECK_EQ(testfw::sorted(leetcode_78::Solution{}.subsets_binary_enumeration(nums)), expected);
    }();
}

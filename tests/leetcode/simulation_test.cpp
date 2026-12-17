#define main simulation_original_main
#include "../../oj/leetcode/simulation.cpp"
#undef main

#include "../test_framework.hpp"

namespace {
std::vector<std::vector<char>> to_board(const std::vector<std::string> &rows) {
    std::vector<std::vector<char>> board;
    for (const auto &row : rows)
        board.emplace_back(row.begin(), row.end());
    return board;
}
}

TEST_CASE(leetcode_36_valid_sudoku) {
    std::vector<std::string> rows{"53..7....", "6..195...", ".98....6.", "8...6...3", "4..8.3..1",
                                  "7...2...6", ".6....28.", "...419..5", "....8..79"};

    auto board = to_board(rows);
    CHECK_TRUE(leetcode_36::Solution{}.isValidSudoku(board));

    rows[0][0] = '8';
    board = to_board(rows);
    CHECK_FALSE(leetcode_36::Solution{}.isValidSudoku(board));
}

TEST_CASE(leetcode_48_rotate_image) {
    leetcode_48::Solution solution;
    std::vector<std::vector<int>> matrix{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    std::vector<std::vector<int>> expected{{7, 4, 1}, {8, 5, 2}, {9, 6, 3}};
    solution.rotate(matrix);
    CHECK_EQ(matrix, expected);

    matrix = {{5, 1, 9, 11}, {2, 4, 8, 10}, {13, 3, 6, 7}, {15, 14, 12, 16}};
    expected = {{15, 13, 2, 5}, {14, 3, 4, 1}, {12, 6, 8, 9}, {16, 7, 10, 11}};
    solution.rotate(matrix);
    CHECK_EQ(matrix, expected);
}

TEST_CASE(leetcode_54_spiral_matrix) {
    leetcode_54::Solution solution;
    std::vector<std::vector<int>> matrix{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    std::vector<int> expected{1, 2, 3, 6, 9, 8, 7, 4, 5};
    CHECK_EQ(solution.spiralOrder(matrix), expected);

    matrix = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    expected = {1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7};
    CHECK_EQ(solution.spiralOrder(matrix), expected);
}

TEST_CASE(leetcode_59_spiral_matrix_ii) {
    leetcode_59::Solution solution;
    std::vector<std::vector<int>> expected{{1, 2, 3}, {8, 9, 4}, {7, 6, 5}};
    CHECK_EQ(solution.generateMatrix(3), expected);

    expected = {{1}};
    CHECK_EQ(solution.generateMatrix(1), expected);
}

TEST_CASE(leetcode_71_simplify_path) {
    leetcode_71::Solution solution;
    CHECK_EQ(solution.simplifyPath("/home/"), std::string("/home"));
    CHECK_EQ(solution.simplifyPath("/home//foo/"), std::string("/home/foo"));
    CHECK_EQ(solution.simplifyPath("/home/user/Documents/../Pictures"), std::string("/home/user/Pictures"));
    CHECK_EQ(solution.simplifyPath("/../"), std::string("/"));
    CHECK_EQ(solution.simplifyPath("/.../a/../b/c/../d/./"), std::string("/.../b/d"));
}

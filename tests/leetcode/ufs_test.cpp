#define main leetcode_ufs_original_main
#include "../../oj/leetcode/ufs.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_765_couples_holding_hands) {
    leetcode_765::Solution solution;
    std::vector<int> row{0, 2, 1, 3};
    CHECK_EQ(solution.minSwapsCouples(row), 1);

    row = {3, 2, 0, 1};
    CHECK_EQ(solution.minSwapsCouples(row), 0);
}

TEST_CASE(leetcode_839_similar_string_groups) {
    leetcode_839::Solution solution;
    std::vector<std::string> strs{"tars", "rats", "arts", "star"};
    CHECK_EQ(solution.numSimilarGroups(strs), 2);

    strs = {"omv", "ovm"};
    CHECK_EQ(solution.numSimilarGroups(strs), 1);
}

TEST_CASE(leetcode_200_number_of_islands) {
    leetcode_200::Solution solution;
    std::vector<std::vector<char>> grid{
        {'1', '1', '1', '1', '0'}, {'1', '1', '0', '1', '0'}, {'1', '1', '0', '0', '0'}, {'0', '0', '0', '0', '0'}};
    CHECK_EQ(solution.numIslands(grid), 1);

    grid = {{'1', '1', '0', '0', '0'}, {'1', '1', '0', '0', '0'}, {'0', '0', '1', '0', '0'}, {'0', '0', '0', '1', '1'}};
    CHECK_EQ(solution.numIslands(grid), 3);
}

TEST_CASE(leetcode_947_most_stones_removed) {
    leetcode_947::Solution solution;
    std::vector<std::vector<int>> stones{{0, 0}, {0, 1}, {1, 0}, {1, 2}, {2, 1}, {2, 2}};
    CHECK_EQ(solution.removeStones(stones), 5);

    stones = {{0, 0}, {0, 2}, {1, 1}, {2, 0}, {2, 2}};
    CHECK_EQ(solution.removeStones(stones), 3);
}

TEST_CASE(leetcode_2092_find_all_people_with_secret) {
    leetcode_2092::Solution solution;
    std::vector<std::vector<int>> meetings{{1, 2, 5}, {2, 3, 8}, {1, 5, 10}};
    CHECK_EQ(solution.findAllPeople(6, meetings, 1), (std::vector<int>{0, 1, 2, 3, 5}));

    meetings = {{3, 1, 3}, {1, 2, 2}, {0, 3, 3}};
    CHECK_EQ(solution.findAllPeople(4, meetings, 3), (std::vector<int>{0, 1, 3}));
}

TEST_CASE(leetcode_2421_number_of_good_paths) {
    leetcode_2421::Solution solution;
    std::vector<int> vals{1, 3, 2, 1, 3};
    std::vector<std::vector<int>> edges{{0, 1}, {0, 2}, {2, 3}, {2, 4}};
    CHECK_EQ(solution.numberOfGoodPaths(vals, edges), 6);

    vals = {1, 1, 2, 2, 3};
    edges = {{0, 1}, {1, 2}, {2, 3}, {2, 4}};
    CHECK_EQ(solution.numberOfGoodPaths(vals, edges), 7);

    vals = {1};
    edges = {};
    CHECK_EQ(solution.numberOfGoodPaths(vals, edges), 1);
}

TEST_CASE(leetcode_200_number_of_islands_v2) {
    leetcode_200_v::Solution solution;
    std::vector<std::vector<char>> grid{
        {'1', '1', '1', '1', '0'}, {'1', '1', '0', '1', '0'}, {'1', '1', '0', '0', '0'}, {'0', '0', '0', '0', '0'}};
    CHECK_EQ(solution.numIslands(grid), 1);

    grid = {{'1', '1', '0', '0', '0'}, {'1', '1', '0', '0', '0'}, {'0', '0', '1', '0', '0'}, {'0', '0', '0', '1', '1'}};
    CHECK_EQ(solution.numIslands(grid), 3);
}

TEST_CASE(leetcode_130_surrounded_regions) {
    leetcode_130::Solution solution;
    std::vector<std::vector<char>> board{
        {'X', 'X', 'X', 'X'}, {'X', 'O', 'O', 'X'}, {'X', 'X', 'O', 'X'}, {'X', 'O', 'X', 'X'}};
    solution.solve(board);
    CHECK_EQ(board, (std::vector<std::vector<char>>{
                        {'X', 'X', 'X', 'X'}, {'X', 'X', 'X', 'X'}, {'X', 'X', 'X', 'X'}, {'X', 'O', 'X', 'X'}}));

    board = {{'X'}};
    solution.solve(board);
    CHECK_EQ(board, (std::vector<std::vector<char>>{{'X'}}));
}

TEST_CASE(leetcode_827_making_a_large_island) {
    leetcode_827::Solution solution;
    std::vector<std::vector<int>> grid{{1, 0}, {0, 1}};
    CHECK_EQ(solution.largestIsland(grid), 3);

    grid = {{1, 1}, {1, 0}};
    CHECK_EQ(solution.largestIsland(grid), 4);

    grid = {{1, 1}, {1, 1}};
    CHECK_EQ(solution.largestIsland(grid), 4);
}

TEST_CASE(leetcode_803_bricks_falling_when_hit) {
    leetcode_803::Solution solution;
    std::vector<std::vector<int>> grid{{1, 0, 0, 0}, {1, 1, 1, 0}};
    std::vector<std::vector<int>> hits{{1, 0}};
    CHECK_EQ(solution.hitBricks(grid, hits), (std::vector<int>{2}));

    grid = {{1, 0, 0, 0}, {1, 1, 0, 0}};
    hits = {{1, 1}, {1, 0}};
    CHECK_EQ(solution.hitBricks(grid, hits), (std::vector<int>{0, 0}));
}

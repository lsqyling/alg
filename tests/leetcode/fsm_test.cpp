#define main leetcode_fsm_original_main
#include "../../oj/leetcode/fsm.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_65_valid_number) {
    leetcode_65::Solution solution;
    CHECK_TRUE(solution.isNumber("0"));
    CHECK_FALSE(solution.isNumber("e"));
    CHECK_FALSE(solution.isNumber("."));
}

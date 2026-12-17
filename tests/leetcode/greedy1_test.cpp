#define main leetcode_greedy1_original_main
#include "../../oj/leetcode/greedy1.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_55_jump_game) {
    leetcode_55::Solution solution;
    std::vector<int> nums{2, 3, 1, 1, 4};
    CHECK_TRUE(solution.canJump(nums));

    nums = {3, 2, 1, 0, 4};
    CHECK_FALSE(solution.canJump(nums));
}

TEST_CASE(leetcode_60_permutation_sequence) {
    leetcode_60::Solution solution;
    CHECK_EQ(solution.getPermutation(3, 3), "213");
    CHECK_EQ(solution.getPermutation(4, 9), "2314");
    CHECK_EQ(solution.getPermutation(3, 1), "123");
}

TEST_CASE(leetcode_68_text_justification) {
    leetcode_68::Solution solution;
    std::vector<std::string> words{"This", "is", "an", "example", "of", "text", "justification."};
    CHECK_EQ(solution.fullJustify(words, 16),
             (std::vector<std::string>{"This    is    an", "example  of text", "justification.  "}));

    words = {"What", "must", "be", "acknowledgment", "shall", "be"};
    CHECK_EQ(solution.fullJustify(words, 16),
             (std::vector<std::string>{"What   must   be", "acknowledgment  ", "shall be        "}));

    words = {"Science", "is", "what",      "we",  "understand", "well",       "enough", "to", "explain",
             "to",      "a",  "computer.", "Art", "is",         "everything", "else",   "we", "do"};
    CHECK_EQ(solution.fullJustify(words, 20),
             (std::vector<std::string>{"Science  is  what we", "understand      well", "enough to explain to",
                                       "a  computer.  Art is", "everything  else  we", "do                  "}));
}

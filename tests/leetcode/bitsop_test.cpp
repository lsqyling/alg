#define main bitsop_original_main
#include "../../oj/leetcode/bitsop.cpp"
#undef main

#include "../test_framework.hpp"

TEST_CASE(leetcode_268_missing_number) {
    std::vector<int> nums{3, 0, 1};
    CHECK_EQ(xor_::leetcode_268::Solution::missingNumber(nums), 2);

    nums = {0, 1};
    CHECK_EQ(xor_::leetcode_268::Solution::missingNumber(nums), 2);

    nums = {9, 6, 4, 2, 3, 5, 7, 0, 1};
    CHECK_EQ(xor_::leetcode_268::Solution::missingNumber(nums), 8);
}

TEST_CASE(leetcode_136_single_number) {
    std::vector<int> nums{2, 2, 1};
    CHECK_EQ(xor_::leetcode_136::Solution::singleNumber(nums), 1);

    nums = {4, 1, 2, 1, 2};
    CHECK_EQ(xor_::leetcode_136::Solution::singleNumber(nums), 4);

    nums = {1};
    CHECK_EQ(xor_::leetcode_136::Solution::singleNumber(nums), 1);
}

TEST_CASE(leetcode_260_single_number_iii) {
    std::vector<int> nums{1, 2, 1, 3, 2, 5};
    CHECK_EQ(testfw::sorted(xor_::leetcode_260::Solution::singleNumber(nums)), testfw::sorted(std::vector<int>{3, 5}));

    nums = {-1, 0};
    CHECK_EQ(testfw::sorted(xor_::leetcode_260::Solution::singleNumber(nums)), testfw::sorted(std::vector<int>{-1, 0}));

    nums = {0, 1};
    CHECK_EQ(testfw::sorted(xor_::leetcode_260::Solution::singleNumber(nums)), testfw::sorted(std::vector<int>{1, 0}));
}

TEST_CASE(leetcode_137_single_number_ii) {
    std::vector<int> nums{2, 2, 3, 2};
    CHECK_EQ(xor_::leetcode_137::Solution::singleNumber(nums), 3);

    nums = {0, 1, 0, 1, 0, 1, 99};
    CHECK_EQ(xor_::leetcode_137::Solution::singleNumber(nums), 99);
}

TEST_CASE(leetcode_231_power_of_two) {
    CHECK_TRUE(bits::leetcode_231::Solution::isPowerOfTwo(1));
    CHECK_TRUE(bits::leetcode_231::Solution::isPowerOfTwo(16));
    CHECK_FALSE(bits::leetcode_231::Solution::isPowerOfTwo(3));
}

TEST_CASE(leetcode_326_power_of_three) {
    CHECK_TRUE(bits::leetcode_326::Solution::isPowerOfThree(27));
    CHECK_FALSE(bits::leetcode_326::Solution::isPowerOfThree(0));
    CHECK_FALSE(bits::leetcode_326::Solution::isPowerOfThree(-1));
}

TEST_CASE(leetcode_201_range_bitwise_and) {
    CHECK_EQ(bits::leetcode_201::Solution::rangeBitwiseAnd(5, 7), 4);
    CHECK_EQ(bits::leetcode_201::Solution::rangeBitwiseAnd(0, 0), 0);
    CHECK_EQ(bits::leetcode_201::Solution::rangeBitwiseAnd(1, 2147483647), 0);
}

TEST_CASE(leetcode_190_reverse_bits) {
    CHECK_EQ(bits::leetcode_190::Solution::reverseBits(43261596u), 964176192u);
    CHECK_EQ(bits::leetcode_190::Solution::reverseBits(2147483644u), 1073741822u);
}

TEST_CASE(leetcode_461_hamming_distance) {
    CHECK_EQ(bits::leetcode_461::Solution::hammingDistance(1, 4), 2);
    CHECK_EQ(bits::leetcode_461::Solution::hammingDistance(3, 1), 1);
}

TEST_CASE(leetcode_2166_design_bitset) {
    bits::leetcode_2166::Bitset bs(5);
    CHECK_EQ(bs.toString(), "00000");

    bs.fix(3);
    CHECK_EQ(bs.toString(), "00010");

    bs.fix(1);
    CHECK_EQ(bs.toString(), "01010");

    bs.flip();
    CHECK_EQ(bs.toString(), "10101");
    CHECK_FALSE(bs.all());

    bs.unfix(0);
    CHECK_EQ(bs.toString(), "00101");

    bs.flip();
    CHECK_EQ(bs.toString(), "11010");
    CHECK_TRUE(bs.one());

    bs.unfix(0);
    CHECK_EQ(bs.toString(), "01010");
    CHECK_EQ(bs.count(), 2);
    CHECK_EQ(bs.toString(), "01010");
}

TEST_CASE(leetcode_29_divide_two_integers) {
    // The namespace leetcode_29 is an empty marker; the implementation of
    // problem 29 follows it as bits::divide.
    CHECK_EQ(bits::divide(10, 3), 3);
    CHECK_EQ(bits::divide(7, -3), -2);
}

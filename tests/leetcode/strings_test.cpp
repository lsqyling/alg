#define main strings_original_main
#include "../../oj/leetcode/strings.cpp"
#undef main

#include "../test_framework.hpp"

namespace {
std::vector<std::vector<std::string>> normalize_groups(std::vector<std::vector<std::string>> groups) {
    for (auto &group : groups)
        group = testfw::sorted(group);
    return testfw::sorted(groups);
}
}

TEST_CASE(leetcode_38_count_and_say) {
    leetcode_38::Solution solution;
    CHECK_EQ(solution.countAndSay(4), std::string("1211"));
    CHECK_EQ(solution.countAndSay(1), std::string("1"));
}

TEST_CASE(leetcode_43_multiply_strings) {
    leetcode_43::Solution solution;
    CHECK_EQ(solution.multiply("2", "3"), std::string("6"));
    CHECK_EQ(solution.multiply("123", "456"), std::string("56088"));
}

TEST_CASE(leetcode_49_group_anagrams) {
    leetcode_49::Solution solution;
    std::vector<std::string> strs{"eat", "tea", "tan", "ate", "nat", "bat"};
    std::vector<std::vector<std::string>> expected{{"bat"}, {"nat", "tan"}, {"ate", "eat", "tea"}};
    CHECK_EQ(normalize_groups(solution.groupAnagrams(strs)), normalize_groups(expected));

    strs = {""};
    expected = {{""}};
    CHECK_EQ(normalize_groups(solution.groupAnagrams(strs)), normalize_groups(expected));

    strs = {"a"};
    expected = {{"a"}};
    CHECK_EQ(normalize_groups(solution.groupAnagrams(strs)), normalize_groups(expected));
}

TEST_CASE(leetcode_58_length_of_last_word) {
    leetcode_58::Solution solution;
    CHECK_EQ(solution.lengthOfLastWord("Hello World"), 5);
    CHECK_EQ(solution.lengthOfLastWord("   fly me   to   the moon  "), 4);
    CHECK_EQ(solution.lengthOfLastWord("luffy is still joyboy"), 6);
}

TEST_CASE(leetcode_93_restore_ip_addresses) {
    leetcode_93::Solution solution;
    std::vector<std::string> expected{"255.255.11.135", "255.255.111.35"};
    CHECK_EQ(testfw::sorted(solution.restoreIpAddresses("25525511135")), testfw::sorted(expected));

    expected = {"0.0.0.0"};
    CHECK_EQ(testfw::sorted(solution.restoreIpAddresses("0000")), testfw::sorted(expected));

    expected = {"1.0.10.23", "1.0.102.3", "10.1.0.23", "10.10.2.3", "101.0.2.3"};
    CHECK_EQ(testfw::sorted(solution.restoreIpAddresses("101023")), testfw::sorted(expected));
}

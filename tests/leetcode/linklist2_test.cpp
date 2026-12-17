#define main leetcode_linklist2_original_main
#include "../../oj/leetcode/linklist2.cpp"
#undef main

#include "../test_framework.hpp"

namespace {
using ListNode = ::ListNode;

ListNode *makeList(const std::vector<int> &values) {
    ListNode dummy;
    ListNode *tail = &dummy;
    for (int value : values) {
        tail->next = new ListNode(value);
        tail = tail->next;
    }
    return dummy.next;
}

std::vector<int> listValues(ListNode *head) {
    std::vector<int> values;
    for (ListNode *node = head; node != nullptr; node = node->next)
        values.push_back(node->val);
    return values;
}
}

TEST_CASE(leetcode_61_rotate_list) {
    CHECK_EQ(listValues(leetcode_61::Solution{}.rotateRight(makeList({1, 2, 3, 4, 5}), 2)),
             (std::vector<int>{4, 5, 1, 2, 3}));
    CHECK_EQ(listValues(leetcode_61::Solution{}.rotateRight(makeList({0, 1, 2}), 4)), (std::vector<int>{2, 0, 1}));
}

TEST_CASE(leetcode_82_remove_duplicates_from_sorted_list_ii) {
    CHECK_EQ(listValues(leetcode_82::Solution{}.deleteDuplicates(makeList({1, 2, 3, 3, 4, 4, 5}))),
             (std::vector<int>{1, 2, 5}));
    CHECK_EQ(listValues(leetcode_82::Solution{}.deleteDuplicates(makeList({1, 1, 1, 2, 3}))), (std::vector<int>{2, 3}));
}

TEST_CASE(leetcode_83_remove_duplicates_from_sorted_list) {
    CHECK_EQ(listValues(leetcode_83::Solution{}.deleteDuplicates(makeList({1, 1, 2}))), (std::vector<int>{1, 2}));
    CHECK_EQ(listValues(leetcode_83::Solution{}.deleteDuplicates(makeList({1, 1, 2, 3, 3}))),
             (std::vector<int>{1, 2, 3}));
}

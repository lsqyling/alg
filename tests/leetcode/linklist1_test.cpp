#define main leetcode_linklist1_original_main
#include "../../oj/leetcode/linklist1.cpp"
#undef main

#include "../test_framework.hpp"

namespace {

ListNode *makeList(const std::vector<int> &values) {
    ListNode dummy(0);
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

ListNode *makeCycleList(const std::vector<int> &values, int pos, ListNode **cycleStart) {
    ListNode *head = makeList(values);
    *cycleStart = nullptr;
    if (pos < 0) return head;

    ListNode *tail = head;
    while (tail->next != nullptr)
        tail = tail->next;
    ListNode *start = head;
    for (int i = 0; i < pos; ++i)
        start = start->next;
    tail->next = start;
    *cycleStart = start;
    return head;
}
}

TEST_CASE(leetcode_141_linked_list_cycle) {
    ListNode *cycleStart = nullptr;
    ListNode *head = makeCycleList({3, 2, 0, -4}, 1, &cycleStart);
    CHECK_TRUE(leetcode_141::Solution::hasCycle(head));

    head = makeCycleList({1, 2}, 0, &cycleStart);
    CHECK_TRUE(leetcode_141::Solution::hasCycle(head));

    head = makeCycleList({1}, -1, &cycleStart);
    CHECK_FALSE(leetcode_141::Solution::hasCycle(head));
}

TEST_CASE(leetcode_142_linked_list_cycle_ii) {
    ListNode *cycleStart = nullptr;
    ListNode *head = makeCycleList({3, 2, 0, -4}, 1, &cycleStart);
    CHECK_TRUE(leetcode_142::Solution{}.detectCycle(head) == cycleStart);

    head = makeCycleList({1, 2}, 0, &cycleStart);
    CHECK_TRUE(leetcode_142::Solution{}.detectCycle(head) == cycleStart);

    head = makeCycleList({1}, -1, &cycleStart);
    CHECK_TRUE(leetcode_142::Solution{}.detectCycle(head) == nullptr);
}

TEST_CASE(leetcode_160_intersection_of_two_linked_lists) {
    ListNode *common = makeList({8, 4, 5});
    ListNode *listA = makeList({4, 1});
    listA->next->next = common;
    ListNode *listB = makeList({5, 6, 1});
    listB->next->next->next = common;
    CHECK_TRUE(leetcode_160::Solution{}.getIntersectionNode(listA, listB) == common);

    common = makeList({2, 4});
    listA = makeList({1, 9, 1});
    listA->next->next->next = common;
    listB = makeList({3});
    listB->next = common;
    CHECK_TRUE(leetcode_160::Solution{}.getIntersectionNode(listA, listB) == common);

    listA = makeList({2, 6, 4});
    listB = makeList({1, 5});
    CHECK_TRUE(leetcode_160::Solution{}.getIntersectionNode(listA, listB) == nullptr);
}

TEST_CASE(leetcode_19_remove_nth_node_from_end_of_list) {
    CHECK_EQ(listValues(leetcode_19::Solution{}.removeNthFromEnd(makeList({1, 2, 3, 4, 5}), 2)),
             (std::vector<int>{1, 2, 3, 5}));
    CHECK_EQ(listValues(leetcode_19::Solution{}.removeNthFromEnd(makeList({1}), 1)),
             (std::vector<int>{}));
    CHECK_EQ(listValues(leetcode_19::Solution{}.removeNthFromEnd(makeList({1, 2}), 1)),
             (std::vector<int>{1}));
}

TEST_CASE(leetcode_23_merge_k_sorted_lists) {
    std::vector<ListNode *> lists{makeList({1, 4, 5}), makeList({1, 3, 4}), makeList({2, 6})};
    CHECK_EQ(listValues(leetcode_23::Solution{}.mergeKLists(lists)),
             (std::vector<int>{1, 1, 2, 3, 4, 4, 5, 6}));

    std::vector<ListNode *> noLists;
    CHECK_EQ(listValues(leetcode_23::Solution{}.mergeKLists(noLists)), (std::vector<int>{}));

    std::vector<ListNode *> oneEmptyList{nullptr};
    CHECK_EQ(listValues(leetcode_23::Solution{}.mergeKLists(oneEmptyList)), (std::vector<int>{}));
}

TEST_CASE(leetcode_206_reverse_linked_list) {
    CHECK_EQ(listValues(leetcode_206::Solution{}.reverseList(makeList({1, 2, 3, 4, 5}))),
             (std::vector<int>{5, 4, 3, 2, 1}));
    CHECK_EQ(listValues(leetcode_206::Solution{}.reverseList(makeList({1, 2}))),
             (std::vector<int>{2, 1}));
    CHECK_EQ(listValues(leetcode_206::Solution{}.reverseList(nullptr)), (std::vector<int>{}));
}

TEST_CASE(leetcode_25_reverse_nodes_in_k_group) {
    CHECK_EQ(listValues(leetcode_25::Solution{}.reverseKGroup(makeList({1, 2, 3, 4, 5}), 2)),
             (std::vector<int>{2, 1, 4, 3, 5}));
    CHECK_EQ(listValues(leetcode_25::Solution{}.reverseKGroup(makeList({1, 2, 3, 4, 5}), 3)),
             (std::vector<int>{3, 2, 1, 4, 5}));
    CHECK_EQ(listValues(leetcode_25::Solution{}.reverseKGroup(makeList({1, 2, 3, 4, 5}), 1)),
             (std::vector<int>{1, 2, 3, 4, 5}));
}

TEST_CASE(leetcode_92_reverse_linked_list_ii) {
    CHECK_EQ(listValues(leetcode_92::Solution{}.reverseBetween(makeList({1, 2, 3, 4, 5}), 2, 4)),
             (std::vector<int>{1, 4, 3, 2, 5}));
    CHECK_EQ(listValues(leetcode_92::Solution{}.reverseBetween(makeList({5}), 1, 1)),
             (std::vector<int>{5}));
}

#define main leetcode_linklist_original_main
#include "../../oj/leetcode/linklist.cpp"
#undef main

#include "../test_framework.hpp"

#include <utility>

namespace {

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

using RandomNode = leetcode_138::Node;

RandomNode *makeRandomList(const std::vector<std::pair<int, int>> &spec) {
    std::vector<RandomNode *> nodes;
    for (const auto &item : spec)
        nodes.push_back(new RandomNode(item.first));
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        nodes[i]->next = i + 1 < nodes.size() ? nodes[i + 1] : nullptr;
        nodes[i]->random = spec[i].second < 0 ? nullptr : nodes[spec[i].second];
    }
    return nodes.empty() ? nullptr : nodes.front();
}

void checkRandomList(RandomNode *original, const std::vector<std::pair<int, int>> &spec, RandomNode *copied) {
    std::vector<RandomNode *> originalNodes;
    for (RandomNode *node = original; node != nullptr; node = node->next)
        originalNodes.push_back(node);
    std::vector<RandomNode *> copiedNodes;
    for (RandomNode *node = copied; node != nullptr; node = node->next)
        copiedNodes.push_back(node);

    CHECK_EQ(originalNodes.size(), spec.size());
    CHECK_EQ(copiedNodes.size(), spec.size());
    if (originalNodes.size() != spec.size() || copiedNodes.size() != spec.size()) return;

    for (std::size_t i = 0; i < spec.size(); ++i) {
        CHECK_EQ(originalNodes[i]->val, spec[i].first);
        CHECK_EQ(copiedNodes[i]->val, spec[i].first);
        CHECK_TRUE(copiedNodes[i] != originalNodes[i]);
        CHECK_TRUE(copiedNodes[i]->next == (i + 1 < spec.size() ? copiedNodes[i + 1] : nullptr));
        if (spec[i].second < 0) {
            CHECK_TRUE(originalNodes[i]->random == nullptr);
            CHECK_TRUE(copiedNodes[i]->random == nullptr);
        } else {
            CHECK_TRUE(originalNodes[i]->random == originalNodes[spec[i].second]);
            CHECK_TRUE(copiedNodes[i]->random == copiedNodes[spec[i].second]);
        }
    }
}
}

TEST_CASE(leetcode_206_reverse_linked_list) {
    CHECK_EQ(listValues(leetcode_62::Solution::reverseList(makeList({1, 2, 3, 4, 5}))),
             (std::vector<int>{5, 4, 3, 2, 1}));
    CHECK_EQ(listValues(leetcode_62::Solution::reverseList(makeList({1, 2}))), (std::vector<int>{2, 1}));
    ListNode *empty = nullptr;
    CHECK_EQ(listValues(leetcode_62::Solution::reverseList(empty)), (std::vector<int>{}));
}

TEST_CASE(leetcode_21_merge_two_sorted_lists) {
    CHECK_EQ(listValues(leetcode_21::Solution::mergeTwoLists(makeList({1, 2, 4}), makeList({1, 3, 4}))),
             (std::vector<int>{1, 1, 2, 3, 4, 4}));
    CHECK_EQ(listValues(leetcode_21::Solution::mergeTwoLists(nullptr, nullptr)), (std::vector<int>{}));
    CHECK_EQ(listValues(leetcode_21::Solution::mergeTwoLists(nullptr, makeList({0}))),
             (std::vector<int>{0}));
}

TEST_CASE(leetcode_2_add_two_numbers) {
    CHECK_EQ(listValues(leetcode_2::Solution::addTwoNumbers(makeList({2, 4, 3}), makeList({5, 6, 4}))),
             (std::vector<int>{7, 0, 8}));
    CHECK_EQ(listValues(leetcode_2::Solution::addTwoNumbers(makeList({0}), makeList({0}))),
             (std::vector<int>{0}));
    CHECK_EQ(listValues(leetcode_2::Solution::addTwoNumbers(makeList({9, 9, 9, 9, 9, 9, 9}),
                                                                         makeList({9, 9, 9, 9}))),
             (std::vector<int>{8, 9, 9, 9, 0, 0, 0, 1}));
}

TEST_CASE(leetcode_86_partition_list) {
    CHECK_EQ(listValues(leetcode_86::Solution::partition(makeList({1, 4, 3, 2, 5, 2}), 3)),
             (std::vector<int>{1, 2, 2, 4, 3, 5}));
    CHECK_EQ(listValues(leetcode_86::Solution::partition(makeList({2, 1}), 2)), (std::vector<int>{1, 2}));
}

TEST_CASE(leetcode_225_implement_stack_using_queues) {
    leetcode_225::MyStack stack;
    stack.push(1);
    stack.push(2);
    CHECK_EQ(stack.top(), 2);
    CHECK_EQ(stack.pop(), 2);
    CHECK_FALSE(stack.empty());
}

TEST_CASE(leetcode_232_implement_queue_using_stacks) {
    leetcode_232::MyQueue queue;
    queue.push(1);
    queue.push(2);
    CHECK_EQ(queue.peek(), 1);
    CHECK_EQ(queue.pop(), 1);
    CHECK_FALSE(queue.empty());
}

TEST_CASE(leetcode_155_min_stack) {
    leetcode_155::MinStack minStack;
    minStack.push(-2);
    minStack.push(0);
    minStack.push(-3);
    CHECK_EQ(minStack.getMin(), -3);
    minStack.pop();
    CHECK_EQ(minStack.top(), 0);
    CHECK_EQ(minStack.getMin(), -2);
}

TEST_CASE(leetcode_641_design_circular_deque) {
    leetcode_641::MyCircularDeque deque(3);
    CHECK_TRUE(deque.insertLast(1));
    CHECK_TRUE(deque.insertLast(2));
    CHECK_TRUE(deque.insertFront(3));
    CHECK_FALSE(deque.insertFront(4));
    CHECK_EQ(deque.getRear(), 2);
    CHECK_TRUE(deque.isFull());
    CHECK_TRUE(deque.deleteLast());
    CHECK_TRUE(deque.insertFront(4));
    CHECK_EQ(deque.getFront(), 4);
}

TEST_CASE(leetcode_23_merge_k_sorted_lists) {
    std::vector<ListNode *> lists{makeList({1, 4, 5}), makeList({1, 3, 4}), makeList({2, 6})};
    CHECK_EQ(listValues(leetcode_23::Solution::mergeKLists(lists)), (std::vector<int>{1, 1, 2, 3, 4, 4, 5, 6}));

    std::vector<ListNode *> noLists;
    CHECK_EQ(listValues(leetcode_23::Solution::mergeKLists(noLists)), (std::vector<int>{}));

    std::vector<ListNode *> oneEmptyList{nullptr};
    CHECK_EQ(listValues(leetcode_23::Solution::mergeKLists(oneEmptyList)), (std::vector<int>{}));
}

TEST_CASE(leetcode_160_intersection_of_two_linked_lists) {
    ListNode *common = makeList({8, 4, 5});
    ListNode *listA = makeList({4, 1});
    listA->next->next = common;
    ListNode *listB = makeList({5, 6, 1});
    listB->next->next->next = common;
    CHECK_TRUE(leetcode_160::Solution::getIntersectionNode(listA, listB) == common);

    common = makeList({2, 4});
    listA = makeList({1, 9, 1});
    listA->next->next->next = common;
    listB = makeList({3});
    listB->next = common;
    CHECK_TRUE(leetcode_160::Solution::getIntersectionNode(listA, listB) == common);

    listA = makeList({2, 6, 4});
    listB = makeList({1, 5});
    CHECK_TRUE(leetcode_160::Solution::getIntersectionNode(listA, listB) == nullptr);
}

TEST_CASE(leetcode_25_reverse_nodes_in_k_group) {
    CHECK_EQ(listValues(leetcode_25::Solution{}.reverseKGroup(makeList({1, 2, 3, 4, 5}), 2)),
             (std::vector<int>{2, 1, 4, 3, 5}));
    CHECK_EQ(listValues(leetcode_25::Solution{}.reverseKGroup(makeList({1, 2, 3, 4, 5}), 3)),
             (std::vector<int>{3, 2, 1, 4, 5}));
    CHECK_EQ(listValues(leetcode_25::Solution{}.reverseKGroup(makeList({1, 2, 3, 4, 5}), 1)),
             (std::vector<int>{1, 2, 3, 4, 5}));
}

TEST_CASE(leetcode_138_copy_list_with_random_pointer) {
    const std::vector<std::pair<int, int>> spec1{{7, -1}, {13, 0}, {11, 4}, {10, 2}, {1, 0}};
    RandomNode *original = makeRandomList(spec1);
    RandomNode *copied = leetcode_138::Solution::copyRandomList(original);
    CHECK_TRUE(copied != nullptr);
    CHECK_TRUE(copied != original);
    checkRandomList(original, spec1, copied);

    const std::vector<std::pair<int, int>> spec2{{1, 1}, {2, 1}};
    original = makeRandomList(spec2);
    copied = leetcode_138::Solution::copyRandomList(original);
    CHECK_TRUE(copied != nullptr);
    CHECK_TRUE(copied != original);
    checkRandomList(original, spec2, copied);

    const std::vector<std::pair<int, int>> spec3{{3, -1}, {3, 0}, {3, -1}};
    original = makeRandomList(spec3);
    copied = leetcode_138::Solution::copyRandomList(original);
    CHECK_TRUE(copied != nullptr);
    CHECK_TRUE(copied != original);
    checkRandomList(original, spec3, copied);

    CHECK_TRUE(leetcode_138::Solution::copyRandomList(nullptr) == nullptr);
}

TEST_CASE(leetcode_234_palindrome_linked_list) {
    ListNode *head = makeList({1, 2, 2, 1});
    CHECK_TRUE(leetcode_234::Solution::isPalindrome(head));
    CHECK_EQ(listValues(head), (std::vector<int>{1, 2, 2, 1}));

    head = makeList({1, 2});
    CHECK_FALSE(leetcode_234::Solution::isPalindrome(head));
    CHECK_EQ(listValues(head), (std::vector<int>{1, 2}));
}

TEST_CASE(leetcode_142_linked_list_cycle_ii) {
    ListNode *cycleStart = nullptr;
    ListNode *head = makeCycleList({3, 2, 0, -4}, 1, &cycleStart);
    CHECK_TRUE(leetcode_142::Solution::detectCycle(head) == cycleStart);

    head = makeCycleList({1, 2}, 0, &cycleStart);
    CHECK_TRUE(leetcode_142::Solution::detectCycle(head) == cycleStart);

    head = makeCycleList({1}, -1, &cycleStart);
    CHECK_TRUE(leetcode_142::Solution::detectCycle(head) == nullptr);
}

TEST_CASE(leetcode_148_sort_list) {
    CHECK_EQ(listValues(leetcode_148::Solution{}.sortList(makeList({4, 2, 1, 3}))), (std::vector<int>{1, 2, 3, 4}));
    CHECK_EQ(listValues(leetcode_148::Solution{}.sortList(makeList({-1, 5, 3, 4, 0}))),
             (std::vector<int>{-1, 0, 3, 4, 5}));
    CHECK_EQ(listValues(leetcode_148::Solution{}.sortList(nullptr)), (std::vector<int>{}));
}

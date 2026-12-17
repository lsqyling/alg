#define main kmp_original_main
#include "../../oj/leetcode/kmp.cpp"
#undef main

#include <optional>
#include "../test_framework.hpp"

namespace {

TreeNode *make_tree(const std::vector<std::optional<int>> &values) {
    if (values.empty() || !values.front().has_value()) return nullptr;

    auto *root = new TreeNode{*values.front()};
    std::queue<TreeNode *> pending;
    pending.push(root);
    std::size_t index = 1;
    while (!pending.empty() && index < values.size()) {
        TreeNode *node = pending.front();
        pending.pop();

        if (index < values.size()) {
            if (values[index].has_value()) {
                node->left = new TreeNode{*values[index]};
                pending.push(node->left);
            }
            ++index;
        }

        if (index < values.size()) {
            if (values[index].has_value()) {
                node->right = new TreeNode{*values[index]};
                pending.push(node->right);
            }
            ++index;
        }
    }
    return root;
}
}

TEST_CASE(leetcode_28_str_str) {
    leetcoce_28::Solution solution;
    CHECK_EQ(solution.strStr("sadbutsad", "sad"), 0);
    CHECK_EQ(solution.strStr("leetcode", "leeto"), -1);
    CHECK_EQ(leetcoce_28::Solution::get_next_array("sad"), (std::vector<int>{-1, 0, 0}));
    CHECK_EQ(leetcoce_28::Solution::get_next_array("leeto"), (std::vector<int>{-1, 0, 0, 0, 0}));
}

TEST_CASE(leetcode_572_subtree_of_another_tree) {
    leetcode_572::Solution solution;

    TreeNode *root = make_tree({3, 4, 5, 1, 2});
    TreeNode *sub_root = make_tree({4, 1, 2});
    CHECK_TRUE(solution.isSubtree(root, sub_root));
    CHECK_FALSE(solution.same(root, sub_root));
    CHECK_TRUE(solution.same(sub_root, sub_root));

    TreeNode *larger_root = make_tree({3, 4, 5, 1, 2, std::nullopt, std::nullopt, std::nullopt, std::nullopt, 0});
    CHECK_FALSE(solution.isSubtree(larger_root, sub_root));
}

#define main leetcode_binarytree_original_main
#include "../../oj/leetcode/binarytree.cpp"
#undef main

#include "../test_framework.hpp"

#include <optional>
#include <queue>

// LeetCode's level-order array representation, using std::nullopt for a
// missing child.  Trailing nullopt values are not significant.
namespace {
using TreeValues = std::vector<std::optional<int>>;

TreeNode *buildTree(const TreeValues &values) {
    if (values.empty() || !values[0]) return nullptr;

    auto root = new TreeNode(*values[0]);
    std::queue<TreeNode *> pending;
    pending.push(root);
    std::size_t i = 1;
    while (!pending.empty() && i < values.size()) {
        auto node = pending.front();
        pending.pop();

        if (i < values.size()) {
            if (values[i]) {
                node->left = new TreeNode(*values[i]);
                pending.push(node->left);
            }
            ++i;
        }
        if (i < values.size()) {
            if (values[i]) {
                node->right = new TreeNode(*values[i]);
                pending.push(node->right);
            }
            ++i;
        }
    }
    return root;
}

TreeValues treeToVector(TreeNode *root) {
    TreeValues result;
    if (root == nullptr) return result;

    std::queue<TreeNode *> pending;
    pending.push(root);
    while (!pending.empty()) {
        auto node = pending.front();
        pending.pop();
        if (node == nullptr) {
            result.push_back(std::nullopt);
            continue;
        }
        result.push_back(node->val);
        pending.push(node->left);
        pending.push(node->right);
    }
    while (!result.empty() && !result.back())
        result.pop_back();
    return result;
}

int treeHeight(TreeNode *root) {
    if (root == nullptr) return 0;
    return 1 + std::max(treeHeight(root->left), treeHeight(root->right));
}

bool isBalancedTree(TreeNode *root) {
    if (root == nullptr) return true;
    if (std::abs(treeHeight(root->left) - treeHeight(root->right)) > 1) return false;
    return isBalancedTree(root->left) && isBalancedTree(root->right);
}

void collectInorder(TreeNode *root, std::vector<int> &values) {
    if (root == nullptr) return;
    collectInorder(root->left, values);
    values.push_back(root->val);
    collectInorder(root->right, values);
}

bool isBalancedBst(TreeNode *root, const std::vector<int> &expectedInorder) {
    if (!isBalancedTree(root)) return false;
    std::vector<int> actualInorder;
    collectInorder(root, actualInorder);
    return actualInorder == expectedInorder;
}

ListNode *buildList(const std::vector<int> &values) {
    ListNode dummy;
    auto tail = &dummy;
    for (int value : values) {
        tail->next = new ListNode(value);
        tail = tail->next;
    }
    return dummy.next;
}
}

TEST_CASE(leetcode_144_binary_tree_preorder_traversal) {
    auto root = buildTree({1, std::nullopt, 2, 3});
    CHECK_EQ(leetcode_144::Solution::preorderTraversal(root), (std::vector<int>{1, 2, 3}));

    CHECK_EQ(leetcode_144::Solution::preorderTraversal(buildTree({})), (std::vector<int>{}));

    root = buildTree({1});
    CHECK_EQ(leetcode_144::Solution::preorderTraversal(root), (std::vector<int>{1}));
}

TEST_CASE(leetcode_94_binary_tree_inorder_traversal) {
    auto root = buildTree({1, std::nullopt, 2, 3});
    const std::vector<int> expected{1, 3, 2};
    CHECK_EQ(leetcode_94::Solution::inorderTraversal(root), expected);
    CHECK_EQ(leetcode_94::Solution::inorderTraversal_Iter(root), expected);
    CHECK_EQ(leetcode_94::Solution::inorderTraversal_Rec(root), expected);

    auto empty = buildTree({});
    CHECK_EQ(leetcode_94::Solution::inorderTraversal(empty), (std::vector<int>{}));
    CHECK_EQ(leetcode_94::Solution::inorderTraversal_Iter(empty), (std::vector<int>{}));
    CHECK_EQ(leetcode_94::Solution::inorderTraversal_Rec(empty), (std::vector<int>{}));

    auto single = buildTree({1});
    CHECK_EQ(leetcode_94::Solution::inorderTraversal(single), (std::vector<int>{1}));
    CHECK_EQ(leetcode_94::Solution::inorderTraversal_Iter(single), (std::vector<int>{1}));
    CHECK_EQ(leetcode_94::Solution::inorderTraversal_Rec(single), (std::vector<int>{1}));
}

TEST_CASE(leetcode_145_binary_tree_postorder_traversal) {
    auto root = buildTree({1, std::nullopt, 2, 3});
    CHECK_EQ(leetcode_145::Solution::postorderTraversal(root), (std::vector<int>{3, 2, 1}));

    CHECK_EQ(leetcode_145::Solution::postorderTraversal(buildTree({})), (std::vector<int>{}));

    root = buildTree({1});
    CHECK_EQ(leetcode_145::Solution::postorderTraversal(root), (std::vector<int>{1}));
}

TEST_CASE(leetcode_102_binary_tree_level_order_traversal) {
    auto root = buildTree({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    CHECK_EQ(leetcode_102::Solution{}.levelOrder(root), (std::vector<std::vector<int>>{{3}, {9, 20}, {15, 7}}));

    root = buildTree({1});
    CHECK_EQ(leetcode_102::Solution{}.levelOrder(root), (std::vector<std::vector<int>>{{1}}));

    CHECK_EQ(leetcode_102::Solution{}.levelOrder(buildTree({})), (std::vector<std::vector<int>>{}));
}

TEST_CASE(leetcode_103_binary_tree_zigzag_level_order_traversal) {
    auto root = buildTree({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    CHECK_EQ(leetcode_103::Solution{}.zigzagLevelOrder(root), (std::vector<std::vector<int>>{{3}, {20, 9}, {15, 7}}));

    root = buildTree({1});
    CHECK_EQ(leetcode_103::Solution{}.zigzagLevelOrder(root), (std::vector<std::vector<int>>{{1}}));

    CHECK_EQ(leetcode_103::Solution{}.zigzagLevelOrder(buildTree({})), (std::vector<std::vector<int>>{}));
}

TEST_CASE(leetcode_662_maximum_width_of_binary_tree) {
    auto root = buildTree({1, 3, 2, 5, 3, std::nullopt, 9});
    CHECK_EQ(leetcode_662::Solution{}.widthOfBinaryTree(root), 4);

    root = buildTree({1, 3, 2, 5, std::nullopt, std::nullopt, 9, 6, std::nullopt, 7});
    CHECK_EQ(leetcode_662::Solution{}.widthOfBinaryTree(root), 7);

    root = buildTree({1, 3, 2, 5});
    CHECK_EQ(leetcode_662::Solution{}.widthOfBinaryTree(root), 2);
}

TEST_CASE(leetcode_104_maximum_depth_of_binary_tree) {
    auto root = buildTree({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    CHECK_EQ(leetcode_104::Solution{}.maxDepth(root), 3);

    root = buildTree({1, std::nullopt, 2});
    CHECK_EQ(leetcode_104::Solution{}.maxDepth(root), 2);
}

TEST_CASE(leetcode_111_minimum_depth_of_binary_tree) {
    auto root = buildTree({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    CHECK_EQ(leetcode_111::Solution{}.minDepth(root), 2);

    root = buildTree({2, std::nullopt, 3, std::nullopt, 4, std::nullopt, 5, std::nullopt, 6});
    CHECK_EQ(leetcode_111::Solution{}.minDepth(root), 5);
}

TEST_CASE(leetcode_297_codec_round_trip) {
    auto root = buildTree({1, 2, 3, std::nullopt, std::nullopt, 4, 5});
    leetcode_297::Codec codec;
    auto restored = codec.deserialize(codec.serialize(root));
    CHECK_EQ(treeToVector(restored), treeToVector(root));
    CHECK_EQ(leetcode_144::Solution::preorderTraversal(restored), leetcode_144::Solution::preorderTraversal(root));
    CHECK_EQ(leetcode_94::Solution::inorderTraversal(restored), leetcode_94::Solution::inorderTraversal(root));

    auto empty = buildTree({});
    auto restored_empty = codec.deserialize(codec.serialize(empty));
    CHECK_EQ(restored_empty, static_cast<TreeNode *>(nullptr));
    CHECK_EQ(treeToVector(restored_empty), treeToVector(empty));
}

TEST_CASE(leetcode_449_bst_codec_round_trip) {
    auto root = buildTree({2, 1, 3});
    leetcode_449::Codec codec;
    auto restored = codec.deserialize(codec.serialize(root));
    CHECK_EQ(treeToVector(restored), treeToVector(root));
    CHECK_EQ(leetcode_144::Solution::preorderTraversal(restored), leetcode_144::Solution::preorderTraversal(root));
    CHECK_EQ(leetcode_94::Solution::inorderTraversal(restored), leetcode_94::Solution::inorderTraversal(root));

    auto empty = buildTree({});
    auto restored_empty = codec.deserialize(codec.serialize(empty));
    CHECK_EQ(restored_empty, static_cast<TreeNode *>(nullptr));
    CHECK_EQ(treeToVector(restored_empty), treeToVector(empty));
}

TEST_CASE(leetcode_105_construct_tree_from_preorder_and_inorder) {
    std::vector<int> preorder{3, 9, 20, 15, 7};
    std::vector<int> inorder{9, 3, 15, 20, 7};
    auto root = leetcode_105::Solution{}.buildTree(preorder, inorder);
    CHECK_EQ(treeToVector(root), (TreeValues{3, 9, 20, std::nullopt, std::nullopt, 15, 7}));

    preorder = {-1};
    inorder = {-1};
    root = leetcode_105::Solution{}.buildTree(preorder, inorder);
    CHECK_EQ(treeToVector(root), (TreeValues{-1}));
}

TEST_CASE(leetcode_958_check_completeness_of_a_binary_tree) {
    auto root = buildTree({1, 2, 3, 4, 5, 6});
    CHECK_TRUE(leetcode_958::Solution{}.isCompleteTree(root));

    root = buildTree({1, 2, 3, 4, 5, std::nullopt, 7});
    CHECK_FALSE(leetcode_958::Solution{}.isCompleteTree(root));
}

TEST_CASE(leetcode_222_count_complete_tree_nodes) {
    auto root = buildTree({1, 2, 3, 4, 5, 6});
    CHECK_EQ(leetcode_222::Solution::countNodes(root), 6);

    CHECK_EQ(leetcode_222::Solution::countNodes(buildTree({})), 0);

    root = buildTree({1});
    CHECK_EQ(leetcode_222::Solution::countNodes(root), 1);
}

TEST_CASE(leetcode_236_lowest_common_ancestor_of_binary_tree) {
    auto root = buildTree({3, 5, 1, 6, 2, 0, 8, std::nullopt, std::nullopt, 7, 4});
    auto p = root->left;  // 5
    auto q = root->right; // 1
    CHECK_EQ(leetcode_236::Solution{}.lowestCommonAncestor(root, p, q), root);

    q = root->left->right->right; // 4
    CHECK_EQ(leetcode_236::Solution{}.lowestCommonAncestor(root, p, q), p);

    root = buildTree({1, 2});
    CHECK_EQ(leetcode_236::Solution{}.lowestCommonAncestor(root, root, root->left), root);
}

TEST_CASE(leetcode_235_lowest_common_ancestor_of_bst) {
    auto root = buildTree({6, 2, 8, 0, 4, 7, 9, std::nullopt, std::nullopt, 3, 5});
    auto p = root->left;  // 2
    auto q = root->right; // 8
    CHECK_EQ(leetcode_235::Solution::lowestCommonAncestor(root, p, q), root);

    q = root->left->right->right; // 5
    CHECK_EQ(leetcode_235::Solution::lowestCommonAncestor(root, p, q), p);

    root = buildTree({2, 1});
    CHECK_EQ(leetcode_235::Solution::lowestCommonAncestor(root, root, root->left), root);
}

TEST_CASE(leetcode_113_path_sum_ii) {
    auto root = buildTree({5, 4, 8, 11, std::nullopt, 13, 4, 7, 2, std::nullopt, std::nullopt, 5, 1});
    auto paths = testfw::sorted(leetcode_113::Solution{}.pathSum(root, 22));
    CHECK_EQ(paths, (std::vector<std::vector<int>>{{5, 4, 11, 2}, {5, 8, 4, 5}}));

    root = buildTree({1, 2, 3});
    CHECK_EQ(leetcode_113::Solution{}.pathSum(root, 5), (std::vector<std::vector<int>>{}));

    root = buildTree({1, 2});
    CHECK_EQ(leetcode_113::Solution{}.pathSum(root, 1), (std::vector<std::vector<int>>{}));
}

TEST_CASE(leetcode_110_balanced_binary_tree) {
    auto root = buildTree({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    CHECK_TRUE(leetcode_110::Solution{}.isBalanced(root));

    root = buildTree({1, 2, 2, 3, 3, std::nullopt, std::nullopt, 4, 4});
    CHECK_FALSE(leetcode_110::Solution{}.isBalanced(root));

    CHECK_TRUE(leetcode_110::Solution{}.isBalanced(buildTree({})));
}

TEST_CASE(leetcode_98_validate_binary_search_tree) {
    auto root = buildTree({2, 1, 3});
    CHECK_TRUE(leetcode_98::Solution{}.isValidBST(root));

    root = buildTree({5, 1, 4, std::nullopt, std::nullopt, 3, 6});
    CHECK_FALSE(leetcode_98::Solution{}.isValidBST(root));
}

TEST_CASE(leetcode_669_trim_a_binary_search_tree) {
    auto root = buildTree({1, 0, 2});
    auto trimmed = leetcode_669::Solution{}.trimBST(root, 1, 2);
    CHECK_EQ(treeToVector(trimmed), (TreeValues{1, std::nullopt, 2}));

    root = buildTree({3, 0, 4, std::nullopt, 2, std::nullopt, std::nullopt, 1});
    trimmed = leetcode_669::Solution{}.trimBST(root, 1, 3);
    CHECK_EQ(treeToVector(trimmed), (TreeValues{3, 2, std::nullopt, 1}));
}

TEST_CASE(leetcode_337_house_robber_iii) {
    auto root = buildTree({3, 2, 3, std::nullopt, 3, std::nullopt, 1});
    CHECK_EQ(leetcode_337::Solution{}.rob(root), 7);

    root = buildTree({3, 4, 5, 1, 3, std::nullopt, 1});
    CHECK_EQ(leetcode_337::Solution{}.rob(root), 9);
}

TEST_CASE(leetcode_95_unique_binary_search_trees_ii) {
    auto trees = leetcode_95::Solution{}.generateTrees(3);
    std::vector<TreeValues> actual;
    for (auto *tree : trees)
        actual.push_back(treeToVector(tree));
    actual = testfw::sorted(actual);

    std::vector<TreeValues> expected{{1, std::nullopt, 2, std::nullopt, 3},
                                     {1, std::nullopt, 3, 2},
                                     {2, 1, 3},
                                     {3, 1, std::nullopt, std::nullopt, 2},
                                     {3, 2, std::nullopt, 1}};
    expected = testfw::sorted(expected);
    CHECK_EQ(actual, expected);

    trees = leetcode_95::Solution{}.generateTrees(1);
    CHECK_EQ(trees.size(), static_cast<std::size_t>(1));
    CHECK_EQ(treeToVector(trees.front()), (TreeValues{1}));
}

TEST_CASE(leetcode_96_unique_binary_search_trees) {
    CHECK_EQ(leetcode_96::Solution{}.numTrees(3), 5);
    CHECK_EQ(leetcode_96::Solution{}.numTrees(1), 1);
}

TEST_CASE(leetcode_99_recover_binary_search_tree) {
    auto root = buildTree({1, 3, std::nullopt, std::nullopt, 2});
    leetcode_99::Solution{}.recoverTree(root);
    CHECK_EQ(treeToVector(root), (TreeValues{3, 1, std::nullopt, std::nullopt, 2}));

    root = buildTree({3, 1, 4, std::nullopt, std::nullopt, 2});
    leetcode_99::Solution{}.recoverTree(root);
    CHECK_EQ(treeToVector(root), (TreeValues{2, 1, 4, std::nullopt, std::nullopt, 3}));
}

TEST_CASE(leetcode_100_same_tree) {
    CHECK_TRUE(leetcode_100::Solution{}.isSameTree(buildTree({1, 2, 3}), buildTree({1, 2, 3})));

    CHECK_FALSE(leetcode_100::Solution{}.isSameTree(buildTree({1, 2}), buildTree({1, std::nullopt, 2})));

    CHECK_FALSE(leetcode_100::Solution{}.isSameTree(buildTree({1, 2, 1}), buildTree({1, 1, 2})));
}

TEST_CASE(leetcode_101_symmetric_tree) {
    CHECK_TRUE(leetcode_101::Solution{}.isSymmetric(buildTree({1, 2, 2, 3, 4, 4, 3})));

    CHECK_FALSE(leetcode_101::Solution{}.isSymmetric(buildTree({1, 2, 2, std::nullopt, 3, std::nullopt, 3})));
}

TEST_CASE(leetcode_106_construct_tree_from_inorder_and_postorder) {
    std::vector<int> inorder{9, 3, 15, 20, 7};
    std::vector<int> postorder{9, 15, 7, 20, 3};
    auto root = leetcode_106::Solution{}.buildTree(inorder, postorder);
    CHECK_EQ(treeToVector(root), (TreeValues{3, 9, 20, std::nullopt, std::nullopt, 15, 7}));

    inorder = {-1};
    postorder = {-1};
    root = leetcode_106::Solution{}.buildTree(inorder, postorder);
    CHECK_EQ(treeToVector(root), (TreeValues{-1}));
}

TEST_CASE(leetcode_107_binary_tree_level_order_traversal_ii) {
    auto root = buildTree({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    CHECK_EQ(leetcode_107::Solution{}.levelOrderBottom(root), (std::vector<std::vector<int>>{{15, 7}, {9, 20}, {3}}));

    root = buildTree({1});
    CHECK_EQ(leetcode_107::Solution{}.levelOrderBottom(root), (std::vector<std::vector<int>>{{1}}));

    CHECK_EQ(leetcode_107::Solution{}.levelOrderBottom(buildTree({})), (std::vector<std::vector<int>>{}));
}

TEST_CASE(leetcode_108_convert_sorted_array_to_binary_search_tree) {
    std::vector<int> nums{-10, -3, 0, 5, 9};
    auto root = leetcode_108::Solution{}.sortedArrayToBST(nums);
    CHECK_TRUE(isBalancedBst(root, nums));
}

TEST_CASE(leetcode_109_convert_sorted_list_to_binary_search_tree) {
    const std::vector<int> nums{-10, -3, 0, 5, 9};
    auto root = leetcode_109::Solution{}.sortedListToBST(buildList(nums));
    CHECK_TRUE(isBalancedBst(root, nums));

    CHECK_EQ(leetcode_109::Solution{}.sortedListToBST(nullptr), static_cast<TreeNode *>(nullptr));
}

TEST_CASE(leetcode_112_path_sum) {
    auto root = buildTree({5, 4, 8, 11, std::nullopt, 13, 4, 7, 2, std::nullopt, std::nullopt, std::nullopt, 1});
    CHECK_TRUE(leetcode_112::Solution{}.hasPathSum(root, 22));

    CHECK_FALSE(leetcode_112::Solution{}.hasPathSum(buildTree({1, 2, 3}), 5));
    CHECK_FALSE(leetcode_112::Solution{}.hasPathSum(buildTree({}), 0));
}

TEST_CASE(leetcode_114_flatten_binary_tree_to_linked_list) {
    auto root = buildTree({1, 2, 5, 3, 4, std::nullopt, 6});
    leetcode_114::Solution{}.flatten(root);
    CHECK_EQ(treeToVector(root), (TreeValues{1, std::nullopt, 2, std::nullopt, 3,
                                             std::nullopt, 4, std::nullopt, 5,
                                             std::nullopt, 6}));

    root = buildTree({0});
    leetcode_114::Solution{}.flatten(root);
    CHECK_EQ(treeToVector(root), (TreeValues{0}));

    leetcode_114::Solution{}.flatten(nullptr);
}

TEST_CASE(leetcode_116_populating_next_right_pointers_in_each_node) {
    using Node = leetcode_116::Node;
    auto *root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->right->left = new Node(6);
    root->right->right = new Node(7);

    CHECK_EQ(leetcode_116::Solution{}.connect(root), root);
    CHECK_EQ(root->next, static_cast<Node *>(nullptr));
    CHECK_EQ(root->left->next, root->right);
    CHECK_EQ(root->right->next, static_cast<Node *>(nullptr));
    CHECK_EQ(root->left->left->next, root->left->right);
    CHECK_EQ(root->left->right->next, root->right->left);
    CHECK_EQ(root->right->left->next, root->right->right);
    CHECK_EQ(root->right->right->next, static_cast<Node *>(nullptr));

    auto *single = new Node(8);
    CHECK_EQ(leetcode_116::Solution{}.connect(single), single);
    CHECK_EQ(single->next, static_cast<Node *>(nullptr));
    CHECK_EQ(leetcode_116::Solution{}.connect(static_cast<Node *>(nullptr)),
             static_cast<Node *>(nullptr));
}

TEST_CASE(leetcode_117_populating_next_right_pointers_in_each_node_ii) {
    using Node = leetcode_117::Node;
    auto *root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->right->right = new Node(7);

    CHECK_EQ(leetcode_117::Solution{}.connect(root), root);
    CHECK_EQ(root->next, static_cast<Node *>(nullptr));
    CHECK_EQ(root->left->next, root->right);
    CHECK_EQ(root->right->next, static_cast<Node *>(nullptr));
    CHECK_EQ(root->left->left->next, root->left->right);
    CHECK_EQ(root->left->right->next, root->right->right);
    CHECK_EQ(root->right->right->next, static_cast<Node *>(nullptr));

    auto *single = new Node(8);
    CHECK_EQ(leetcode_117::Solution{}.connect(single), single);
    CHECK_EQ(single->next, static_cast<Node *>(nullptr));
    CHECK_EQ(leetcode_117::Solution{}.connect(static_cast<Node *>(nullptr)),
             static_cast<Node *>(nullptr));
}

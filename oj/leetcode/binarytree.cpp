#include "../utilities.hpp"
#include <algorithm>
#include <queue>
#include <unordered_map>
#include <utility>

namespace leetcode_144 {
//144. Binary Tree Preorder Traversal
class Solution {
public:
    static std::vector<int> preorderTraversal(TreeNode *root) {
        if (root == nullptr) return {};
        std::vector<int> result;
        std::stack<TreeNode *> s;
        s.push(root);
        while (!s.empty()) {
            auto node = s.top();
            result.push_back(node->val);
            s.pop();
            if (node->right) s.push(node->right);
            if (node->left) s.push(node->left);
        }
        return result;
    }
};
}

namespace leetcode_94 {
// 94. Binary Tree Inorder Traversal
class Solution {
public:
    static std::vector<int> inorderTraversal(TreeNode *root) {
        if (root == nullptr) return {};
        std::vector<int> ans;
        std::stack<TreeNode *> st;
        auto node = root;
        while (!st.empty() || node) {
            if (node) {
                st.push(node);
                node = node->left;
            } else {
                node = st.top();
                ans.push_back(node->val);
                st.pop();
                node = node->right;
            }
        }
        return ans;
    }

    static std::vector<int> inorderTraversal_Iter(TreeNode *root) {
        std::vector<int> res;
        std::stack<TreeNode *> st;
        TreeNode *cur = root;
        while (cur || !st.empty()) {
            // 一路向左, 沿途压栈
            while (cur) {
                st.push(cur);
                cur = cur->left;
            }
            // 弹出栈顶即为最左未访问节点
            cur = st.top();
            st.pop();
            res.push_back(cur->val); // 访问
            cur = cur->right;        // 转向右子树
        }
        return res;
    }

    static std::vector<int> inorderTraversal_Rec(TreeNode *root) {
        std::vector<int> res;
        inorder(root, res);
        return res;
    }

private:
    static void inorder(TreeNode *node, std::vector<int> &res) {
        if (!node) return;
        inorder(node->left, res);
        res.push_back(node->val);
        inorder(node->right, res);
    }
};
}

namespace leetcode_145 {
//145. Binary Tree Postorder Traversal
class Solution {
public:
    static std::vector<int> postorderTraversal(TreeNode *root) {
        if (root == nullptr) return {};
        std::stack<TreeNode *> st;
        std::vector<int> ans;
        auto node = root;
        TreeNode *r{nullptr};
        while (!st.empty() || node) {
            if (node) {
                st.push(node);
                node = node->left;
            } else {
                node = st.top();
                if (node->right && node->right != r) {
                    node = node->right;
                } else {
                    st.pop();
                    ans.push_back(node->val);
                    r = node;
                    node = nullptr;
                }
            }
        }
        return ans;
    }
};
}

namespace leetcode_102 {
//102. Binary Tree Level Order Traversal
class Solution {
public:
    std::vector<std::vector<int>> levelOrder(TreeNode *root) {
        if (root == nullptr) return {};

        l = r = 0;
        queue[r++] = root;
        std::vector<std::vector<int>> ans;
        while (l < r) {
            int size = r - l;
            std::vector<int> layer;
            for (int i = 0; i < size; ++i) {
                auto node = queue[l++];
                layer.push_back(node->val);
                if (node->left) queue[r++] = node->left;
                if (node->right) queue[r++] = node->right;
            }
            ans.push_back(layer);
        }
        return ans;
    }

private:
    TreeNode *queue[2001];
    int l, r;
};
}

namespace leetcode_103 {
//103. Binary Tree Zigzag Level Order Traversal
class Solution {
public:
    std::vector<std::vector<int>> zigzagLevelOrder(TreeNode *root) {
        if (root == nullptr) return {};

        l = r = 0;
        queue[r++] = root;
        std::vector<std::vector<int>> ans;
        bool left = true;
        while (l < r) {
            std::vector<int> layer;
            int size = r - l;
            if (left) {
                for (int i = l; i < r; ++i)
                    layer.push_back(queue[i]->val);
            } else {
                for (int i = r - 1; i >= l; --i)
                    layer.push_back(queue[i]->val);
            }
            left = !left;
            for (int i = 0; i < size; ++i) {
                auto node = queue[l++];
                if (node->left) queue[r++] = node->left;
                if (node->right) queue[r++] = node->right;
            }
            ans.push_back(layer);
        }

        return ans;
    }

private:
    TreeNode *queue[2001];
    int l, r;
};
}

namespace leetcode_662 {
//662. Maximum Width of Binary Tree
class Solution {
public:
    int widthOfBinaryTree(TreeNode *root) {
        int ans = 1;
        l = r = 0;
        queue[r] = root;
        nums[r++] = 1;
        while (l < r) {
            int size = r - l;
            ans = std::max(ans, nums[r - 1] - nums[l] + 1);

            for (int i = 0; i < size; ++i) {
                auto node = queue[l];
                auto id = nums[l++];
                if (node->left) {
                    queue[r] = node->left;
                    nums[r++] = 2 * id;
                }
                if (node->right) {
                    queue[r] = node->right;
                    nums[r++] = 2 * id + 1;
                }
            }
        }
        return ans;
    }

private:
    TreeNode *queue[3001];
    int nums[3001];
    int l, r;
};
}

namespace leetcode_104 {
//104. Maximum Depth of Binary Tree
class Solution {
public:
    int maxDepth(TreeNode *root) {
        if (root == nullptr) return 0;
        return std::max(maxDepth(root->left), maxDepth(root->right)) + 1;
    }
};
}

namespace leetcode_111 {
//111. Minimum Depth of Binary Tree
class Solution {
public:
    int minDepth(TreeNode *root) {
        if (root == nullptr) return 0;
        if (root->left == nullptr && root->right == nullptr) return 1;

        int lmin = std::numeric_limits<int>::max();
        int rmin = std::numeric_limits<int>::max();

        if (root->left) lmin = minDepth(root->left);
        if (root->right) rmin = minDepth(root->right);

        return std::min(lmin, rmin) + 1;
    }
};
}

namespace leetcode_297 {
//297. Serialize and Deserialize Binary Tree
class Codec {
public:
    // Encodes a tree to a single string.
    std::string serialize(TreeNode *root) {
        std::string ans;
        serialize_s(root, ans);
        return ans;
    }

    // Decodes your encoded data to tree.
    TreeNode *deserialize(std::string data) {
        auto vals = split(data, ',');
        int i = 0;
        return deserialize_s(vals, i);
    }

    //private:
    void serialize_s(TreeNode *root, std::string &s) {
        if (root == nullptr) {
            s += "#,";
            return;
        }
        s += std::to_string(root->val) + ",";
        serialize_s(root->left, s);
        serialize_s(root->right, s);
    }

    TreeNode *deserialize_s(std::vector<std::string> &vals, int &i) {
        auto &cur = vals[i++];
        if (cur == "#") return nullptr;

        auto root = new TreeNode(std::stoi(cur));
        root->left = deserialize_s(vals, i);
        root->right = deserialize_s(vals, i);

        return root;
    }

    static std::vector<std::string> split(std::string_view str, char delimiter) {
        std::vector<std::string> ans;
        size_t b = 0;
        size_t e = str.find(delimiter);

        while (e != std::string_view::npos) {
            if (e != b) ans.emplace_back(str.substr(b, e - b));
            b = e + 1;
            e = str.find(delimiter, b);
        }
        if (b != str.size()) ans.emplace_back(str.substr(b, e));
        return ans;
    }
};
}

namespace leetcode_449 {
//449. Serialize and Deserialize BST
class Codec {
public:
    // Encodes a tree to a single string.
    std::string serialize(TreeNode *root) {
        std::string ans;
        if (root == nullptr) return ans;

        int i = 0;
        l = r = 0;
        queue[r++] = root;
        ans += std::to_string(root->val) + ",";
        while (l < r) {
            auto size = r - l;
            for (int j = 0; j < size; ++j) {
                auto node = queue[l++];
                if (node->left) {
                    ans += std::to_string(node->left->val) + ",";
                    queue[r++] = node->left;
                } else
                    ans += "#,";
                if (node->right) {
                    ans += std::to_string(node->right->val) + ",";
                    queue[r++] = node->right;
                } else
                    ans += "#,";
            }
        }
        return ans;
    }

    // Decodes your encoded data to tree.
    TreeNode *deserialize(std::string data) {
        auto vals = split(data, ',');
        if (vals.empty()) return nullptr;

        int i = 0;
        l = r = 0;
        auto root = new TreeNode(std::stoi(vals[i++]));
        queue[r++] = root;

        while (l < r) {
            auto size = r - l;
            for (int j = 0; j < size; ++j) {
                auto node = queue[l++];
                node->left = generate_node(vals[i++]);
                if (node->left) queue[r++] = node->left;
                node->right = generate_node(vals[i++]);
                if (node->right) queue[r++] = node->right;
            }
        }
        return root;
    }

private:
    static TreeNode *generate_node(std::string str) {
        return str == "#" ? nullptr : new TreeNode(std::stoi(str));
    }

    static std::vector<std::string> split(std::string_view str, char delimiter) {
        std::vector<std::string> ans;
        size_t b = 0;
        size_t e = str.find(delimiter);
        while (e != std::string_view::npos) {
            if (e != b) ans.emplace_back(str.substr(b, e - b));
            b = e + 1;
            e = str.find(delimiter, b);
        }
        if (b != str.size()) ans.emplace_back(str.substr(b, e));
        return ans;
    }

    TreeNode *queue[10001];
    int l, r;
};
}

namespace leetcode_105 {
//105. Construct Binary Tree from Preorder and Inorder Traversal
class Solution {
public:
    TreeNode *buildTree(std::vector<int> &preorder, std::vector<int> &inorder) {
        pre = &preorder;
        in = &inorder;
        for (int i = 0; i < inorder.size(); ++i)
            in2i[inorder[i]] = i;
        return generate_tree(0, int(preorder.size()) - 1, 0, int(inorder.size()) - 1);
    }

    TreeNode *generate_tree(int preL, int preR, int inL, int inR) {
        if (inL > inR) return nullptr;

        auto root = new TreeNode((*pre)[preL]);
        int k = in2i[(*pre)[preL]];
        int numleft = in2i[(*pre)[preL]] - inL;

        root->left = generate_tree(preL + 1, preL + numleft, inL, k - 1);
        root->right = generate_tree(preL + numleft + 1, preR, k + 1, inR);

        return root;
    }

private:
    std::unordered_map<int, int> in2i;
    std::vector<int> *pre;
    std::vector<int> *in;
};
}

namespace leetcode_958 {
//958. Check Completeness of a Binary Tree
class Solution {
public:
    bool isCompleteTree(TreeNode *root) {
        if (root == nullptr) return true;

        l = r = 0;
        queue[r++] = root;
        bool leaf = false;
        while (l < r) {
            auto size = r - l;
            for (int i = 0; i < size; ++i) {
                auto node = queue[l++];
                if (node->left == nullptr && node->right) return false;
                if (leaf && (node->left || node->right)) return false;

                if (node->left) queue[r++] = node->left;
                if (node->right) queue[r++] = node->right;

                if (node->left == nullptr || node->right == nullptr) leaf = true;
            }
        }
        return true;
    }

private:
    TreeNode *queue[1001];
    int l, r;
};
}

namespace leetcode_222 {
//222. Count Complete Tree Nodes
class Solution {
public:
    static int countNodes(TreeNode *root) {
        if (root == nullptr) return 0;

        int level = 0;
        auto node = root;
        while (node->left) {
            node = node->left;
            ++level;
        }

        int low = 1 << level;
        int high = (1 << (level + 1)) - 1;
        while (low < high) {
            int mid = (high - low + 1) / 2 + low;
            if (exists(root, level, mid))
                low = mid;
            else
                high = mid - 1;
        }
        return low;
    }

    static bool exists(TreeNode *root, int level, int k) {
        int bits = 1 << (level - 1);
        auto node = root;
        while (node && bits) {
            if ((k & bits) == 0)
                node = node->left;
            else
                node = node->right;
            bits >>= 1;
        }
        return node != nullptr;
    }
};
}

namespace leetcode_236 {
//236. Lowest Common Ancestor of a Binary Tree
class Solution {
public:
    TreeNode *lowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q) {
        if (root == nullptr || root == p || root == q) return root;

        auto l = lowestCommonAncestor(root->left, p, q);
        auto r = lowestCommonAncestor(root->right, p, q);
        if (l && r) return root;
        if (l == nullptr && r == nullptr) return nullptr;
        return l ? l : r;
    }
};
}

namespace leetcode_235 {
//235. Lowest Common Ancestor of a Binary Search Tree
class Solution {
public:
    static TreeNode *lowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q) {
        auto node = root;
        while (true) {
            if (p->val < node->val && q->val < node->val)
                node = node->left;
            else if (p->val > node->val && q->val > node->val)
                node = node->right;
            else
                break;
        }
        return node;
    }
};
}

namespace leetcode_113 {
//113. Path Sum II
class Solution {
public:
    std::vector<std::vector<int>> pathSum(TreeNode *root, int targetSum) {
        if (root == nullptr) return {};

        dfs(root, 0, targetSum);
        return ans;
    }

    void dfs(TreeNode *node, int sum, int targetsum) {
        if (node->left == nullptr && node->right == nullptr) {
            if (sum + node->val == targetsum) {
                path.push_back(node->val);
                ans.push_back(path);
                path.pop_back();
                return;
            }
        } else {
            path.push_back(node->val);
            if (node->left) dfs(node->left, sum + node->val, targetsum);
            if (node->right) dfs(node->right, sum + node->val, targetsum);

            path.pop_back();
        }
    }

private:
    std::vector<std::vector<int>> ans;
    std::vector<int> path;
};
}

namespace leetcode_110 {
//110. Balanced Binary Tree
class Solution {
public:
    bool isBalanced(TreeNode *root) {
        if (root == nullptr) return true;
        return std::abs(height(root->left) - height(root->right)) <= 1 && isBalanced(root->left) &&
               isBalanced(root->right);
    }

    int height(TreeNode *root) {
        if (root == nullptr) return 0;
        return std::max(height(root->left), height(root->right)) + 1;
    }
};
}

namespace leetcode_98 {
//98. Validate Binary Search Tree
class Solution {
public:
    bool isValidBST(TreeNode *root) {
        return valid(root, std::numeric_limits<int64_t>::min(), std::numeric_limits<int64_t>::max());
    }

    bool valid(TreeNode *root, int64_t lower, int64_t upper) {
        if (root == nullptr) return true;
        if (root->val <= lower || root->val >= upper) return false;

        return valid(root->left, lower, root->val) && valid(root->right, root->val, upper);
    }
};
}

namespace leetcode_669 {
//669. Trim a Binary Search Tree
class Solution {
public:
    TreeNode *trimBST(TreeNode *root, int low, int high) {
        if (root == nullptr) return nullptr;

        if (root->val < low) return trimBST(root->right, low, high);
        if (root->val > high) return trimBST(root->left, low, high);

        root->left = trimBST(root->left, low, high);
        root->right = trimBST(root->right, low, high);

        return root;
    }
};
}

namespace leetcode_337 {
//337. House Robber III
class Solution {
public:
    int rob(TreeNode *root) {
        auto rootstatus = dfs(root);
        return std::max(rootstatus.selected, rootstatus.notselected);
    }

private:
    struct subtree_status {
        int selected;
        int notselected;
    };

    subtree_status dfs(TreeNode *root) {
        if (root == nullptr) return {0, 0};

        auto l = dfs(root->left);
        auto r = dfs(root->right);

        int selected = root->val + l.notselected + r.notselected;
        int notselected = std::max(l.notselected, l.selected) + std::max(r.notselected, r.selected);

        return {selected, notselected};
    }
};
}

namespace leetcode_95 {
// 95. 不同的二叉搜索树 II
class Solution {
public:
    std::vector<TreeNode *> generateTrees(int n) {
        if (n == 0) return {};
        return build(1, n);
    }

private:
    std::vector<TreeNode *> build(int l, int r) {
        std::vector<TreeNode *> res;
        if (l > r) {
            res.push_back(nullptr);
            return res;
        }
        // 枚举根节点
        for (int i = l; i <= r; ++i) {
            auto leftList = build(l, i - 1);
            auto rightList = build(i + 1, r);
            // 笛卡尔组合左右子树
            for (TreeNode *left : leftList) {
                for (TreeNode *right : rightList) {
                    auto root = new TreeNode(i);
                    root->left = left;
                    root->right = right;
                    res.push_back(root);
                }
            }
        }
        return res;
    }
};
}

namespace leetcode_96 {
// 96. 不同的二叉搜索树
class Solution {
public:
    int numTrees(int n) {
        std::vector<int> dp(n + 1, 0);
        dp[0] = 1;
        dp[1] = 1;

        for (int i = 2; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                dp[i] += dp[j] * dp[i - 1 - j];
            }
        }
        return dp[n];
    }
};
}

namespace leetcode_99 {
// 恢复二叉树
class Solution {
public:
    void recoverTree(TreeNode *root) {
        inorder(root);
        // 交换两个节点的值,不改变其结构
        std::swap(first->val, second->val);
    }

    void inorder(TreeNode *node) {
        if (!node) return;
        inorder(node->left);
        if (prev && prev->val > node->val) {
            if (!first) first = prev;
            second = node;
        }
        prev = node;
        inorder(node->right);
    }

private:
    TreeNode *first{};
    TreeNode *second{};
    TreeNode *prev{};
};
}

namespace leetcode_100 {
// 100. 相同的树
class Solution {
public:
    bool isSameTree(TreeNode *p, TreeNode *q) {
        if (!p || !q) return p == q;
        return p->val == q->val && isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
    }
};
}

namespace leetcode_101 {
// 101. 对称二叉树
class Solution {
public:
    bool isSymmetric(TreeNode *root) {
        if (!root) return true;
        return mirror(root->left, root->right);
    }

private:
    bool mirror(TreeNode *a, TreeNode *b) {
        if (!a && !b) return true;
        if (!a || !b) return false;
        if (a->val != b->val) return false;
        return mirror(a->left, b->right) && mirror(a->right, b->left);
    }
};
}

namespace leetcode_106 {
// 106. 从中序与后序遍历序列构造二叉树
class Solution {
public:
    TreeNode *buildTree(std::vector<int> &inorder, std::vector<int> &postorder) {
        int n = inorder.size();
        // 中序值 -> 下标
        for (int i = 0; i < n; ++i) {
            pos[inorder[i]] = i;
        }
        return build(postorder, 0, n - 1, 0, n - 1);
    }
    TreeNode *build(std::vector<int> &postorder, int postL, int postR, int inL, int inR) {
        if (postL > postR) return nullptr;
        int rootVal = postorder[postR];
        int idx = pos[rootVal];
        int leftSize = idx - inL;
        int rightSize = inR - idx;
        auto root = new TreeNode(rootVal);
        root->left = build(postorder, postL, postL + leftSize - 1, inL, idx - 1);
        root->right = build(postorder, postL + leftSize, postR - 1, idx + 1, inR);

        return root;
    }

private:
    std::unordered_map<int, int> pos;
};
}

namespace leetcode_107 {
// 107. 二叉树的层序遍历 II
class Solution {
public:
    std::vector<std::vector<int>> levelOrderBottom(TreeNode *root) {
        std::vector<std::vector<int>> res;
        if (!root) return res;

        std::queue<TreeNode *> q;
        q.push(root);

        while (!q.empty()) {
            int levelSize = q.size();
            std::vector<int> cur;
            for (int i = 0; i < levelSize; ++i) {
                auto node = q.front();
                q.pop();
                cur.push_back(node->val);

                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            res.push_back(cur);
        }

        std::reverse(res.begin(), res.end());
        return res;
    }
};
}

namespace leetcode_108 {
// 108. 将有序数组转换为二叉搜索树
class Solution {
public:
    TreeNode *sortedArrayToBST(std::vector<int> &nums) {
        return build(nums, 0, nums.size() - 1);
    }

private:
    TreeNode *build(std::vector<int> &nums, int l, int r) {
        if (l > r) return nullptr;
        int mid = l + (r - l) / 2;
        auto root = new TreeNode(nums[mid]);
        root->left = build(nums, l, mid - 1);
        root->right = build(nums, mid + 1, r);
        return root;
    }
};
}

namespace leetcode_109 {
// 109. 有序链表转换二叉搜索树
class Solution {
public:
    TreeNode *sortedListToBST(ListNode *head) {
        int n = 0;
        for (auto p = head; p; p = p->next)
            ++n;
        cur = head;
        return build(0, n - 1);
    }
    TreeNode *build(int l, int r) {
        if (l > r) return nullptr;
        int mid = l + (r - l) / 2;
        // 左子树
        auto left = build(l, mid - 1);
        // 在根: 此时cur 指向中序遍历的第mid节点
        auto root = new TreeNode(cur->val);
        cur = cur->next;
        // 右子树
        root->left = left;
        root->right = build(mid + 1, r);
        return root;
    }

private:
    ListNode *cur{nullptr};
};
}

namespace leetcode_112 {
// 112. 路径总和
class Solution {
public:
    bool hasPathSum(TreeNode *root, int targetSum) {
        // 空树一定不存在路径
        if (!root) return false;
        // 叶子节点的情况
        if (!root->left && !root->right) {
            return root->val == targetSum;
        }
        // 非叶子节点的情况:
        return hasPathSum(root->left, targetSum - root->val) || hasPathSum(root->right, targetSum - root->val);
    }
};
}

namespace leetcode_114 {
// 114. 二叉树展开为链表
class Solution {
public:
    void flatten(TreeNode* root) {
        // 空树直接返回
        if (!root) return;
        // 展开左子树
        flatten(root->left);
        // 展开右子树
        flatten(root->right);
        // 找到左子树展开链的最优节点
        auto pre = root->left;
        if (pre) {
            while (pre->right) {
                pre = pre->right;
            }
            pre->right = root->right;
            root->right = root->left;
            root->left = nullptr;
        }
    }
};
}

namespace leetcode_116 {
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};

class Solution {
public:
    Node* connect(Node* root) {
        // 空树返回节点
        if (!root) return root;
        auto leftmost = root;
        while (leftmost->left) {
            auto node = leftmost;
            // 顺着 next 指针遍历当前层，为下一层建立连接
            while (node) {
                // 自己节点内部:
                node->left->next = node->right;
                // 跨节点: 自己右孩子-> 邻居左孩子
                if (node->next) {
                    node->right->next = node->next->left;
                }
                node = node->next;
            }

            leftmost = leftmost->left;
        }
        return root;
    }
};
}

namespace leetcode_117 {
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
// 117. 填充每个节点的下一个右侧节点指针 II
class Solution {
public:
    Node* connect(Node* root) {
        // 空树
        if (!root) return root;
        auto cur = root;
        while (cur) {
            // 使用栈上的dummy 节点 O(1)空间
            Node dummy;
            auto tail = &dummy;
            // 遍历当前层把下一层节点串起来
            while (cur) {
                if (cur->left) {
                    tail->next = cur->left;
                    tail = tail->next;
                }
                if (cur->right) {
                    tail->next = cur->right;
                    tail = tail->next;
                }
                // 沿next走当前层下一个
                cur = cur->next;
            }
            // 下一层的第一个节点
            cur = dummy.next;
        }
        return root;
    }
};
}































int main() {
    std::string str{"#,#,#,abc,e,,ef,e,#,"};
    auto ans = leetcode_297::Codec::split(str, ',');
    for (auto &s : ans)
        std::cout << s << std::endl;
    std::cout << ans.size() << std::endl;

    return 0;
}

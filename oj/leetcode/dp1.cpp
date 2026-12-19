#include "../utilities.hpp"
#include <algorithm>
#include <limits>

/**
 * 动态规划（Dynamic Programming，简称 DP）是一种用于求解具有重叠子问题和最优子结构特性的优化问题的算法设计思想。
 * 其核心思想是将复杂问题分解为更小的子问题，通过保存子问题的解避免重复计算，从而高效地求得原问题的最优解。
 *
 *
*/

namespace leetcode_44 {
// 44. Wildcard Matching
class Solution {
public:
    bool isMatch(std::string s, std::string p) {
        int m = s.size(), n = p.size();
        // 定义 dp[i][j] 表示 s 的前 i 个字符和 p 的前 j 个字符是否匹配。
        std::vector<std::vector<bool>> dp(m + 1, std::vector<bool>(n + 1, false));
        // 空字符串和空模式匹配
        dp[0][0] = true;
        // 处理模式以 * 开头的情况，例如 "***a"
        for (int j = 1; j <= n; ++j) {
            if (p[j - 1] == '*') {
                dp[0][j] = dp[0][j - 1];
            }
        }
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (p[j - 1] == '?' || p[j - 1] == s[i - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else if (p[j - 1] == '*') {
                    dp[i][j] = dp[i - 1][j] || dp[i][j - 1];
                }
            }
        }
        return dp[m][n];
    }
};
}

namespace leetcode_62 {
// 62. 不同路径
class Solution {
public:
    int uniquePaths(int m, int n) {
        // 设 dp[i][j] 表示从 (0,0) 到 (i,j) 的不同路径数。
        std::vector<std::vector<int>> dp(m, std::vector<int>(n, 1));
        // 初始化
        // 第一行：只能一直向右 → dp[0][j] = 1
        // 第一列：只能一直向下 → dp[i][0] = 1
        //  状态转移方程
        // dp[i][j] = dp[i-1][j] + dp[i][j-1]
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
            }
        }

        return dp[m - 1][n - 1];
    }
};
}

namespace leetcode_63 {
// 63. 不同路径 II
class Solution {
public:
    int uniquePathsWithObstacles(std::vector<std::vector<int>> &obstacleGrid) {
        int m = obstacleGrid.size();
        int n = obstacleGrid[0].size();

        // 起点或终点有障碍，直接返回 0
        if (obstacleGrid[0][0] == 1 || obstacleGrid[m - 1][n - 1] == 1) {
            return 0;
        }
        // 设 dp[i][j] 表示从 (0,0) 到 (i,j) 的不同路径数。
        std::vector<std::vector<long>> dp(m, std::vector<long>(n, 0));
        // 初始化起点
        dp[0][0] = 1;
        // 初始化第一行
        for (int j = 1; j < n; ++j) {
            if (obstacleGrid[0][j] == 0) {
                dp[0][j] = dp[0][j - 1]; // 只能从左边来
            }
            // 否则保持0（有障碍）
        }
        // 初始化第一列
        for (int i = 1; i < m; ++i) {
            if (obstacleGrid[i][0] == 0) {
                dp[i][0] = dp[i - 1][0]; // 只能从上面来
            }
            // 否则保持0 （有障碍）
        }
        // 填充其余格子
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                if (obstacleGrid[i][j] == 0) {
                    dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
                }
                // 否则 dp[i][j] 保持 0
            }
        }

        return dp[m - 1][n - 1];
    }
};
}

namespace leetcode_70 {
// 70. 爬楼梯
// f(n) = f(n-1) + f(n-2)
class Solution {
public:
    int climbStairs(int n) {
        int p = 1;
        int q = 1;
        while (--n) {
            auto t = p + q;
            p = q;
            q = t;
        }
        return q;
    }
};
}

namespace leetcode_97 {
// 97. 交错字符串
class Solution {
public:
    bool isInterleave(std::string s1, std::string s2, std::string s3) {
        int m = s1.size(), n = s2.size();
        if (m + n != s3.size()) return false;
        // dp[i][j]: s1 前 i 个 + s2 前 j 个 能否交错形成 s3 前 i + j个?
        std::vector<std::vector<bool>> dp(m + 1, std::vector<bool>(n + 1, false));
        dp[0][0] = true;

        for (int i = 0; i <= m; ++i) {
            for (int j = 0; j <= n; ++j) {
                if (i == 0 && j == 0) continue;
                int k = i + j - 1; // s3 当前下标

                // 从 s1 取
                if (i > 0 && dp[i - 1][j] && s1[i - 1] == s3[k]) {
                    dp[i][j] = true;
                }
                // 从 s2 取
                if (j > 0 && dp[i][j - 1] && s2[j - 1] == s3[k]) {
                    dp[i][j] = true;
                }
            }
        }

        return dp[m][n];
    }
};
}

namespace leetcode_118 {
// 118. 杨辉三角
class Solution {
public:
    std::vector<std::vector<int>> generate(int numRows) {
        std::vector<std::vector<int>> res(numRows);
        for (int i = 0; i < numRows; ++i) {
            // 当前行的长度为i+1, 填1
            res[i] = std::vector<int>(i + 1, 1);
            // 中间元素 = 上一行左边 + 上一行正上方
            for (int j = 1; j < i; ++j) {
                res[i][j] = res[i-1][j-1] + res[i-1][j];
            }
        }

        return res;
    }
};
}

namespace leetcode_119 {
// 119. 杨辉三角 II
class Solution {
public:
    std::vector<int> getRow(int rowIndex) {
        std::vector<int> row(rowIndex + 1, 1);
        for (int i = 1; i <= rowIndex; ++i) {
            row[i] = 1LL * row[i-1] * (rowIndex - i + 1) / i;
        }
        return row;
    }
};
}

namespace leetcode_120 {
// 120. 三角形最小路径和
class Solution {
public:
    int minimumTotal(std::vector<std::vector<int>>& triangle) {
        // dp[i]: i 行到底部的最小路径和
        std::vector<int> dp(triangle.back());
        int n = triangle.size();
        for (int i = n - 2; i >= 0; --i) {
            for (int j = 0; j <= i; ++j) {
                dp[j] = triangle[i][j] + std::min(dp[j], dp[j+1]);
            }
        }
        return dp[0];
    }
};
}

namespace leetcode_121 {
// 121. 买卖股票的最佳时机
class Solution {
public:
    int maxProfit(std::vector<int>& prices) {
        int buy = -prices[0];   // 持有股票的最大收益
        int sell = 0;           // 不持有股票的最大收益
        for (int i = 1; i < prices.size(); ++i) {
            // 今天卖出
            sell = std::max(sell, buy + prices[i]);
            // 今天买入(一次性买入)
            buy = std::max(buy, -prices[i]);
        }

        return sell;
    }
};
}

namespace leetcode_122 {
// 122. 买卖股票的最佳时机 II
class Solution {
public:
    int maxProfit(std::vector<int>& prices) {
        int profit = 0;
        for (int i = 1; i < prices.size(); ++i) {
            if (prices[i] > prices[i-1]) {
                profit += prices[i] - prices[i-1];
            }
        }
        return profit;
    }
};
}


namespace leetcode_123 {
// 123. 买卖股票的最佳时机 III
class Solution {
public:
    int maxProfit(std::vector<int>& prices) {
        // 四个状态初始化为第0天
        // 完成了 0 笔交易、持有第 1 股时的最大收益（负数 = 成本）
        int buy1 = -prices[0];
        // 完成了 1 笔交易、空仓时的最大收益
        int sell1 = 0;
        // 完成了 1 笔交易、持有第 2 股时的最大收益
        int buy2 = -prices[0];
        // 完成了 2 笔交易、空仓时的最大收益
        int sell2 = 0;

        for (int i = 1; i < prices.size(); ++i) {
            int p = prices[i];

            // 空仓→买入第 1 股；或继续持有
            int newBuy1 = std::max(buy1, -p);
            // 持有→卖出第 1 股；或继续空仓
            int newSell1 = std::max(sell1, buy1 + p);
            // 空仓→买入第 2 股；或继续持有
            int newBuy2 = std::max(buy2, sell1 - p);
            // 持有→卖出第 2 股；或继续空仓
            int newSell2 = std::max(sell2, buy2 + p);

            buy1 = newBuy1;
            sell1 = newSell1;
            buy2 = newBuy2;
            sell2 = newSell2;
        }

        return sell2;
    }
};
}

namespace leetcode_124 {
// 124. 二叉树中的最大路径和
class Solution {
public:
    int maxPathSum(TreeNode* root) {
        dfs(root);
        return ans;
    }

    // 返回：从 node 出发，单侧向下能得到的最大路径和
    int dfs(TreeNode *node) {
        if (!node) return 0;
        // 左子树贡献
        int left = std::max(0, dfs(node->left));
        // 右子树贡献
        int right = std::max(0, dfs(node->right));
        // 以 node 为拐点，走两侧的路径和 —— 更新全局答案
        ans = std::max(ans, node->val + left + right);

        // 返回给父节点：只能选一侧继续向上
        return node->val + std::max(left, right);
    }
private:
    int ans{std::numeric_limits<int>::min()};
};
}






































int main(int argc, char *argv[]) {
    return 0;
}

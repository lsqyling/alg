#include "../utilities.hpp"
/**
 * 单调栈（Monotonic Stack）是一种在普通栈的基础上，对内部元素加上了“单调性”约束的特殊数据结构。
 * 它看似只是普通栈的“升级版”，却能将原本需要 O (n2) 时间复杂度的问题，一键优化到O(n) ，堪
 * 称处理“寻找最近最值”类问题的“神器”。
 *
 * 工作原理示例
 * 以维护一个单调递增栈为例（栈底到栈顶元素从小到大），假设当前遍历到的元素为 a[i]：
 * 如果 a[i] 大于栈顶元素，说明不会破坏递增规则，直接将 a[i] 入栈。
 * 如果 a[i] 小于或等于栈顶元素，说明栈顶元素“挡路”了。此时必须不断弹出栈顶元素，直到栈顶元素小于 a[i]（或栈为空），
 * 然后再将 a[i] 入栈
 *
 **/

namespace leetcode_84 {
// 84. 柱状图中最大的矩形
class Solution {
public:
    int largestRectangleArea(std::vector<int> &heights) {
        // 1. 添加首尾哨兵 0，简化边界处理
        heights.insert(heights.begin(), 0);
        heights.push_back(0);

        // 单调递增栈，存储下标
        std::stack<int> stk;
        int n = static_cast<int>(heights.size());
        int maxArea = 0;

        // 2. 遍历数组
        for (int i = 0; i < n; ++i) {
            // 当当前高度小于栈顶高度时，说明找到了栈顶元素右侧的第一个较小值
            while (!stk.empty() && heights[i] < heights[stk.top()]) {
                int h = heights[stk.top()];
                stk.pop();

                // 弹出后，新的栈顶就是左侧第一个较小值的下标
                // i 是右侧第一个较小值的下标
                int w = i - stk.top() - 1;
                maxArea = std::max(maxArea, w * h);
            }
            stk.push(i);
        }

        return maxArea;
    }
};
}

namespace leetcode_85 {
// 85. 最大矩形
class Solution {
public:
    int maximalRectangle(std::vector<std::vector<char>> &matrix) {
        int m = matrix.size();
        int n = matrix[0].size();

        std::vector<int> heights(n, 0);
        int maxArea = 0;

        for (int i = 0; i < m; ++i) {
            // 更新当前行作为底边时各列的高度
            for (int j = 0; j < n; ++j) {
                if (matrix[i][j] == '1') {
                    heights[j] += 1;
                } else
                    heights[j] = 0;
            }
            // 计算当前直方图的最大矩形面积并更新全局结果
            maxArea = std::max(maxArea, largestRectangleArea(heights));
        }

        return maxArea;
    }

private:
    int largestRectangleArea(std::vector<int> &heights) {
        int n = static_cast<int>(heights.size());
        int maxArea = 0;
        std::stack<int> stk;

        for (int i = 0; i <= n; ++i) {
            int currHeight = (i == n ? 0 : heights[i]);
            while (!stk.empty() && currHeight < heights[stk.top()]) {
                int h = heights[stk.top()];
                stk.pop();
                int w = stk.empty() ? i : i - stk.top() - 1;
                maxArea = std::max(maxArea, w * h);
            }
            stk.push(i);
        }
        return maxArea;
    }
};
}

int main() {
    return 0;
}

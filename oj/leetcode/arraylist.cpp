//
// Created by 10580.
//
#include "../utilities.hpp"

namespace leetcode_2208 {
/*
 * 2208. Minimum Operations to Halve Array Sum
 * You are given an array nums of positive integers. In one operation, you can choose any number
 * from nums and reduce it to exactly half the number.
 * (Note that you may choose this reduced number in future operations.)
 *
 * Return the minimum number of operations to reduce the sum of nums by at least half.
 *
 */

class Solution {
public:
     static int halveArray(std::vector<int>& nums) {
        std::priority_queue<long> heap;
        long sum = 0;
        for (auto item: nums)
        {
            heap.push((long)item << 20);
            sum += ((long)item << 20);
        }
        sum /= 2;

        int ans = 0;
        for (long minus = 0, tmp; minus < sum; ++ans)
        {
            tmp = heap.top();
            heap.pop();
            tmp /= 2;
            minus += tmp;
            heap.push(tmp);
        }

        return ans;
    }
};
}

namespace leetcode_73 {
// 73. 矩阵置零
class Solution {
public:
    void setZeroes(std::vector<std::vector<int>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();

        bool flag_row0 = false;
        bool flag_col0 = false;
        // 检查第一行是否有0
        for (int j = 0; j < n; ++j) {
            if (matrix[0][j] == 0) {
                flag_row0 = true;
                break;
            }
        }
        // 检查第一列是否有0
        for (int i = 0; i < m; ++i) {
            if (matrix[i][0] == 0) {
                flag_col0 = true;
                break;
            }
        }
        // 用第一行和第一列作为标记数组
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                if (matrix[i][j] == 0) {
                    matrix[i][0] = 0;
                    matrix[0][j] = 0;
                }
            }
        }
        // 根据标记置0
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                if (matrix[i][0] == 0 || matrix[0][j] == 0) {
                    matrix[i][j] = 0;
                }
            }
        }
        // 处理第一行
        if (flag_row0) {
            for (int j = 0; j < n; ++j) {
                matrix[0][j] = 0;
            }
        }
        // 处理第一列
        if (flag_col0) {
            for (int i = 0; i < m; ++i) {
                matrix[i][0] = 0;
            }
        }
    }
};
}













int main()
{
    return 0;
}


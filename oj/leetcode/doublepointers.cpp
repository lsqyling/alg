#include "../utilities.hpp"

/**
 * 双指针法，顾名思义，就是在算法中同时使用两个指针（或者索引）来遍历数据结构（通常是数组、链表或字符串），
 * 以达到特定目的。
 *
 * 双指针法的核心思想是通过用空间换时间的方式，将原本需要多重循环（O(n²) 时间复杂度）的问题，
 * 优化为通过单次或更少次数的遍历（O(n) 时间复杂度）来解决。它通过巧妙地移动两个指针，排除不必要的计算，
 * 从而显著提高算法效率。
 */

namespace leetcode_31 {
// 31. Next Permutation
class Solution {
public:
    void nextPermutation(std::vector<int>& nums) {
        // step1. 从右向左找到第一个下降的位置 nums[i] < nums[i+1]
        int i = nums.size() - 2;
        while (i >= 0 && nums[i] >= nums[i+1]) {
            --i;
        }
        if (i >= 0) {
            // step2. 从右向左找到第一个大于 nums[i] 的 nums[j]
            int j = nums.size() - 1;
            while (nums[j] <= nums[i]) {
                --j;
            }
            // step3. 交换
            std::swap(nums[i], nums[j]);
        }
        // Step 4: 反转 i+1 到末尾
        std::reverse(nums.begin() + i + 1, nums.end());
    }
};
}

namespace leetcode_75 {
// 75. 颜色分类
class Solution {
public:
    void sortColors(std::vector<int>& nums) {
        // low 指向下一个 0 应该放置的位置（初始为 0）
        int low = 0;
        // mid 指向当前扫描的元素（初始为 0）
        int mid = 0;
        // high 指向下一个 2 应该放置的位置（初始为 n-1）
        int high = nums.size() - 1;
        while (mid <= high) {
            if (nums[mid] == 0) {
                std::swap(nums[mid], nums[low]);
                ++mid;
                ++low;
            }
            else if (nums[mid] == 1) {
                ++mid;
            }
            else {
                std::swap(nums[mid], nums[high]);
                --high;
            }
        }
    }
};
}

namespace leetcode_80 {
// 80. 删除有序数组中的重复项 II
class Solution {
public:
    int removeDuplicates(std::vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        // 边界条件 n <= 2
        if (n <= 2) return n;
        // slow 指向下一个要写入的位置
        // 因为前两个元素无论是否相同，都一定是合法的，所以从索引 2 开始
        int slow = 2;
        // fast 为遍历指针，寻找下一个要保留的元素
        int fast = 2;
        while (fast < n) {
            if (nums[fast] != nums[slow-2]) {
                nums[slow] = nums[fast];
                ++slow;
            }
            ++fast;
        }

        return slow;
    }
};
}

namespace leetcode_88 {
// 88. 合并两个有序数组
class Solution {
public:
    void merge(std::vector<int>& nums1, int m, std::vector<int>& nums2, int n) {
        int i = m - 1;
        int j = n - 1;
        int k = m + n - 1;

        while (i >= 0 && j >= 0) {
            if (nums1[i] >= nums2[j]) {
                nums1[k--] = nums1[i--];
            }
            else {
                nums1[k--] = nums2[j--];
            }
        }
        while (j >= 0) {
            nums1[k--] = nums2[j--];
        }
    }
};
}















int main(int argc, char *argv[]) {
    return 0;
}
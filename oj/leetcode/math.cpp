#include "../utilities.hpp"

/**
 *
 * 数学方面的算法: 最大公约数，最小公倍数，快速幂，排列
*/


namespace leetcode_50 {
// 50. Pow(x, n)
class Solution {
public:
    double myPow(double x, int n) {
        // 转换 n 为 long long 防止 -2^31 取反溢出
        long long exp = n;
        if (exp < 0) {
            x = 1.0 / x;
            exp = -exp;
        }

        double result = 1.0;
        double base = x;

        while (exp > 0) {
            if (exp & 1) {
                result *= base;
            }
            base *= base;
            exp >>= 1;
        }

        return result;
    }
};
}

namespace leetcode_66 {
// 66. 加一
class Solution {
public:
    std::vector<int> plusOne(std::vector<int>& digits) {
        int r = 1;
        for (int i = digits.size() - 1; i >= 0; --i) {
            int cur = digits[i] + r;
            digits[i] = cur % 10;
            r = cur / 10;
        }
        if (r) {
            // 可能的进位
            digits.insert(digits.begin(), r);
        }

        return digits;
    }
};
}

namespace leetcode_67 {
// 67. 二进制求和
class Solution {
public:
    std::string addBinary(std::string a, std::string b) {
        std::string res;
        int i = a.size() - 1;
        int j = b.size() - 1;
        int carry = 0;

        while (i >= 0 || j >= 0 || carry) {
            int sum = carry;
            if (i >= 0) {
                sum += a[i] - '0';
                --i;
            }
            if (j >= 0) {
                sum += b[j] - '0';
                --j;
            }
            res += '0' + (sum % 2);
            carry = sum / 2;
        }

        std::reverse(res.begin(), res.end());
        return res;
    }
};
}

namespace leetcode_89 {
// 89. 格雷编码
class Solution {
public:
    std::vector<int> grayCode(int n) {
        std::vector<int> result;
        for (int i = 0; i < (1 << n); ++i) {
            result.push_back(i ^ (i >> 1));
        }
        return result;
    }
};
}






































int main() {
    return 0;
}
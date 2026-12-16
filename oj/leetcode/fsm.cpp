#include "../utilities.hpp"


/**
 * 有限状态自动机（Finite State Machine，简称 FSM），
 * 也称为有限状态机或有限自动机（Finite Automaton, FA），
 * 是计算机科学中用于建模系统行为的一种数学计算模型。它在编译原理、正则表达式、协议设计、游戏 AI、词法分析等领域有广泛应用。
 *
 * 什么是有限状态自动机？
 * 它是一个抽象机器，在任意时刻处于有限个状态中的某一个。
 * 根据输入和当前状态，按照转移规则跳转到下一个状态。
 * 状态数量是有限的（故名“有限”）。 ✅ 核心思想：“状态 + 输入 → 新状态”
 */

namespace leetcode_65 {
// 65. 有效数字
class Solution {
public:
    bool isNumber(std::string s) {
        // 定义状态数量和接受状态
        const int START = 0;
        std::vector<int> accept = {2, 3, 5, 8}; // 合法结束状态

        // 构建转移表: trans[state][char_type]
        // char_type: 0=sign, 1=digit, 2=dot, 3=exp, 4=other
        std::vector<std::vector<int>> trans = {
                // sign, digit, dot, exp, other
                {1,    2,     4,   -1,   -1}, // 0: start
                {-1,   2,     4,   -1,   -1}, // 1: sign
                {-1,   2,     3,   6,    -1}, // 2: integer part
                {-1,   5,    -1,   6,    -1}, // 3: dot after integer
                {-1,   5,    -1,  -1,    -1}, // 4: dot without integer
                {-1,   5,    -1,   6,    -1}, // 5: fractional part
                {7,    8,    -1,  -1,    -1}, // 6: exponent 'e/E'
                {-1,   8,    -1,  -1,    -1}, // 7: exponent sign
                {-1,   8,    -1,  -1,    -1}  // 8: exponent integer
        };

        int state = START;

        for (char c : s) {
            int char_type = get_char_type(c);
            if (char_type == 4) return false; // other -> invalid

            state = trans[state][char_type];
            if (state == -1) return false;
        }

        // 检查是否在合法结束状态
        for (auto acc : accept) {
            if (state == acc) {
                return true;
            }
        }
        return false;
    }


    static int get_char_type(char c) {
        if (c == '+' || c == '-') return 0; // sign
        if (std::isdigit(c)) return 1;          // digit
        if (c == '.') return 2;            // dot
        if (c == 'e' || c == 'E') return 3; // exp
        return 4; // other (invalid)
    }
};
}



























int main() {
    return 0;
}
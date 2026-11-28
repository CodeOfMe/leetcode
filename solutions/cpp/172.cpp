// 172. Factorial Trailing Zeroes
#include "common.h"
class Solution {
public:
    // 计算 n! 的末尾零个数，递归：n/5 + (n/5)! 的末尾零
    int trailingZeroes(int n) {
        return n == 0 ? 0 : n / 5 + trailingZeroes(n / 5);
    }
};

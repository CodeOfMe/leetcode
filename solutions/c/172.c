// 172. Factorial Trailing Zeroes
#include "common.h"

// 计算 n! 的末尾零个数，使用递归方式：每个 5 贡献一个零
int trailingZeroes(int n) {
    return n == 0 ? 0 : n / 5 + trailingZeroes(n / 5);
}

// 397. Integer Replacement
#include "common.h"

// 输入一个整数 n，返回将其变为 1 所需的最少操作次数。
// 每次操作可以是将当前数字除以 2（若为偶数），或加减 1 使其变为偶数。
//  - 若 n 等于 1，则无需任何操作，直接返回 0。
//  - 如果 n 为偶数，则递归处理 n / 2，结果加 1 作为当前操作次数。
//  - 如果 n 为奇数，则分别尝试 n + 1 和 n - 1 两种情况，取最小操作次数再加 1。
//
// 注意：n = 2^31 - 1 时 n + 1 会溢出 int（Python 是任意精度整数），
// 所以内部用 long long 递推。
static int helper(long long n) {
    if (n == 1) return 0;
    if (n % 2 == 0) return helper(n / 2) + 1;
    int a = helper(n + 1);
    int b = helper(n - 1);
    return (a < b ? a : b) + 1;
}

int integerReplacement(int n) {
    return helper((long long)n);
}

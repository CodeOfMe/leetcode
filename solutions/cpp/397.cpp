// 397. Integer Replacement
#include "common.h"

class Solution {
    // 输入整数 n，返回把它变为 1 的最少操作次数。偶数除以 2，奇数取 n+1 / n-1 中较优的。
    // n = 2^31 - 1 时 n + 1 会溢出 int（Python 是任意精度整数），内部用 long long。
    int helper(long long n) {
        if (n == 1) return 0;
        if (n % 2 == 0) return helper(n / 2) + 1;
        return std::min(helper(n + 1), helper(n - 1)) + 1;
    }

public:
    int integerReplacement(int n) {
        return helper((long long)n);
    }
};

// 343. Integer Break
#include "common.h"

// 整数分割：把 n 拆成至少两个正整数之和，求最大乘积
int integerBreak(int n) {
    // pre 存储 n 小于 7 时的预计算结果
    int pre[64];
    pre[0] = 0; pre[1] = 1; pre[2] = 1; pre[3] = 2; pre[4] = 4; pre[5] = 6; pre[6] = 9;
    if (n < 7) return pre[n];  // n < 7 直接返回预计算结果

    // n >= 7 时动态规划递推
    for (int i = 7; i <= n; i++) {
        int a = pre[i - 2] * 2;
        int b = pre[i - 3] * 3;
        pre[i] = a > b ? a : b;
    }
    return pre[n];
}

// 343. Integer Break
#include "common.h"

class Solution {
public:
    // 整数分割：把 n 拆成至少两个正整数之和，求最大乘积
    int integerBreak(int n) {
        // pre 存储 n 小于 7 时的预计算结果
        vector<int> pre = {0, 1, 1, 2, 4, 6, 9};
        if (n < 7) return pre[n];    // n < 7 直接返回预计算结果

        // n >= 7 时动态规划递推
        for (int i = 7; i <= n; i++) {
            pre.push_back(max(pre[i - 2] * 2, pre[i - 3] * 3));
        }
        return pre.back();
    }
};

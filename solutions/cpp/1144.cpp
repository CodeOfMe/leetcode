// 1144. Make Array Zigzag By Movement
#include "common.h"
class Solution {
public:
    int movesToMakeZigzag(vector<int>& N) {
        int n = N.size();
        vector<int> moves(n); // 每个元素变成 zigzag 所需移动次数
        for (int i = 0; i < n; i++) {
            int mn = INT_MAX; // 左右邻居的最小值
            if (i - 1 >= 0) mn = min(mn, N[i - 1]);
            if (i + 1 < n) mn = min(mn, N[i + 1]);
            moves[i] = max(0, N[i] - mn + 1);
        }
        int even = 0, odd = 0; // 偶数位之和 / 奇数位之和
        for (int i = 0; i < n; i++) {
            if (i % 2 == 0) even += moves[i];
            else odd += moves[i];
        }
        return min(even, odd);
    }
};

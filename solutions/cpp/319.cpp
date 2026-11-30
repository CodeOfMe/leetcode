// 319. Bulb Switcher
#include "common.h"

class Solution {
public:
    // 亮着的灯数等于 1..n 中完全平方数的个数，即 floor(sqrt(n))
    int bulbSwitch(int n) {
        int r = (int)sqrt((double)n);
        // 修正浮点误差，保证 r 是不超过 n 的最大整数平方根
        while (1LL * (r + 1) * (r + 1) <= n) r++;
        while (1LL * r * r > n) r--;
        return r;
    }
};

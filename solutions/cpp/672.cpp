// 672. Bulb Switcher II
#include "common.h"
class Solution {
public:
    // 灯位以 2/3 为模循环，只需考虑前 3 盏灯；按组合数与操作次数上界取 min。
    int flipLights(int n, int m) {
        n = min(n, 3);
        return min(1 << n, 1 + m * n);
    }
};

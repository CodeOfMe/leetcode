// 365. 水壶问题
#include "common.h"

class Solution {
public:
    // 从 min(a,b) 往下暴力找最大公约数
    int gcd(int a, int b) {
        for (int i = min(a, b); i >= 1; i--) {
            if (a % i == 0 && b % i == 0) return i;
        }
        return 0;
    }

    bool canMeasureWater(int x, int y, int z) {
        int div = (x * y) ? gcd(x, y) : 0;   // x,y 有零时 div 记为 0
        if (div) return (z % div == 0) && (z <= x + y);
        return z == 0;
    }
};

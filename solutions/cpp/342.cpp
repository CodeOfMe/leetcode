// 342. Power of Four
#include "common.h"

class Solution {
public:
    // 判断给定整数是否是 4 的幂
    bool isPowerOfFour(int num) {
        if (num < 0) return false;   // 小于 0 直接返回 false

        int i = 1;                   // 从 1 开始，因为 4 的幂至少从 1 起
        while (i < num) i *= 4;      // 逐步乘以 4
        return i == num;             // 最终相等则为 4 的幂
    }
};

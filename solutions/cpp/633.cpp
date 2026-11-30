// 633. Sum of Square Numbers
#include "common.h"

class Solution {
public:
    // 遍历 0..sqrt(c)，检查 c - i*i 是否为完全平方数
    bool judgeSquareSum(int c) {
        long long cc = c;
        for (long long i = 0; i * i <= cc; i++) {
            long long rem = cc - i * i;
            long long s = (long long)sqrt((double)rem);
            while ((s + 1) * (s + 1) <= rem) s++;
            while (s * s > rem) s--;
            if (s * s == rem) return true;
        }
        return false;
    }
};

// 400. Nth Digit of a Number
#include "common.h"
class Solution {
public:
    int findNthDigit(int n) {
        // 按位数分组逐组减去，定位目标数字所在区间，再取出对应位上的字符
        long long start = 1, size = 1, step = 9;
        long long nn = n;
        while (nn > size * step) {
            nn -= size * step;
            size += 1; step *= 10; start *= 10;
        }
        long long num = start + (nn - 1) / size;   // 目标数字本身
        int idx = (int)((nn - 1) % size);          // 在该数字字符串里的下标
        return to_string(num)[idx] - '0';
    }
};

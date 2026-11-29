// 29. Divide Two Integers
#include "common.h"
class Solution {
public:
    // 用二进制左移做快速减法实现除法，最后钳制到 32 位范围
    int divide(int dividend, int divisor) {
        // 判断结果正负号
        bool positive = (dividend < 0) == (divisor < 0);
        long long a = llabs((long long)dividend);
        long long b = llabs((long long)divisor);
        long long res = 0;

        while (a >= b) {
            long long temp = b, i = 1;
            // 快速减法：temp 不断左移倍增
            while (a >= temp) {
                a -= temp;
                res += i;
                i <<= 1;
                temp <<= 1;
            }
        }

        if (!positive) res = -res;

        // 钳制到 [-2^31, 2^31-1]，溢出时按 LeetCode 约定返回 INT_MAX
        if (res < (long long)INT_MIN) return INT_MAX;
        if (res > (long long)INT_MAX) return INT_MAX;
        return (int)res;
    }
};

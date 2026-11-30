// 371. Sum of Two Integers
#include "common.h"
class Solution {
public:
    // 用异或求不进位和、与后左移求进位，循环直到进位为 0。
    // 用 32 位无符号整数模拟固定位宽，避免有符号溢出未定义行为。
    int getSum(int a, int b) {
        unsigned int ua = (unsigned int)a;
        unsigned int ub = (unsigned int)b;
        while (ub) {
            unsigned int carry = (ua & ub) << 1; // 进位部分
            ua = ua ^ ub;                        // 不进位部分
            ub = carry;
        }
        return (int)ua; // 按补码解释回 int
    }
};

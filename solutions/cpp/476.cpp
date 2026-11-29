// 476. Number Complement
#include "common.h"
class Solution {
public:
    // 计算 num 二进制表示（去掉前导 0）中每一位取反后的值，等价于与全 1 掩码异或
    int findComplement(int num) {
        unsigned int mask = 0, v = (unsigned int)num;
        while (v > 0) { mask = (mask << 1) | 1u; v >>= 1; }
        return (int)((unsigned int)num ^ mask);
    }
};

// 190. Reverse Bits
#include "common.h"
class Solution {
public:
    // 把 32 位无符号整数的二进制位整体反转（对应 Python 的 bin(n)[2:].zfill(32)[::-1]）
    uint32_t reverseBits(uint32_t n) {
        uint32_t res = 0;
        for (int i = 0; i < 32; i++) {
            res = (res << 1) | (n & 1u);
            n >>= 1;
        }
        return res;
    }
};

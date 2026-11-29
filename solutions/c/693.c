// 693. Binary Number with Alternating Bits
#include "common.h"

bool hasAlternatingBits(int n) {
    // 逐位检查相邻位是否不同，对应 Python 的 all(a != b for ...)
    int prev = n & 1;
    n >>= 1;
    while (n > 0) {
        int bit = n & 1;
        if (bit == prev) return false;
        prev = bit;
        n >>= 1;
    }
    return true;
}

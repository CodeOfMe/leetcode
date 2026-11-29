// 693. Binary Number with Alternating Bits
#include "common.h"
class Solution {
public:
    // n ^ (n>>1) 全为 1 时即为交替位
    bool hasAlternatingBits(int n) {
        long long x = (long long)n ^ ((long long)n >> 1);
        return (x & (x + 1)) == 0;
    }
};

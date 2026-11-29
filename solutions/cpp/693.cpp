// 693. Binary Number with Alternating Bits
#include "common.h"
class Solution {
public:
    // n ^ (n>>1) 应该全为 1；全 1 时加 1 进位后为 0
    bool hasAlternatingBits(int n) {
        long long x = (long long)n ^ ((long long)n >> 1);
        return (x & (x + 1)) == 0;
    }
};

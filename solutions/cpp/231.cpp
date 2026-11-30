// 231. Power of Two
#include "common.h"
class Solution {
public:
    // 逐个枚举 2 的幂，直到超过 n 为止
    bool isPowerOfTwo(int n) {
        long long p = 1;
        while (p <= n) {
            if (p == n) return true;
            p *= 2;
        }
        return false;
    }
};

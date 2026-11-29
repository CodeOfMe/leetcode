// 869. Reordered Power of 2
#include "common.h"
class Solution {
public:
    // 判断 N 重排数字后能否成为 2 的幂：与某个 2^c (c<32) 的数字计数相同即可
    bool reorderedPowerOf2(int N) {
        int target[10] = {0};
        int t = N;
        if (t == 0) target[0] = 1;
        while (t > 0) { target[t % 10]++; t /= 10; }
        for (int c = 0; c < 32; c++) {
            int p = 1 << c;
            int pc[10] = {0};
            if (p == 0) pc[0] = 1;
            while (p > 0) { pc[p % 10]++; p /= 10; }
            bool eq = true;
            for (int d = 0; d < 10; d++) if (pc[d] != target[d]) { eq = false; break; }
            if (eq) return true;
        }
        return false;
    }
};

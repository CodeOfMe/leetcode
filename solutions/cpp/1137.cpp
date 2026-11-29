// 1137. The N-th Tribonacci Number
#include "common.h"
class Solution {
public:
    int tribonacci(int n) {
        int t0 = 0, t1 = 1, t2 = 1; // 前三个 tribonacci 数
        for (int i = 0; i < n; i++) {
            int nt = t0 + t1 + t2;
            t0 = t1; t1 = t2; t2 = nt;
        }
        return t0;
    }
};

// 1137. The N-th Tribonacci Number
#include "common.h"

// 迭代计算第 n 个 tribonacci 数，初始 t0,t1,t2 = 0,1,1
int tribonacci(int n) {
    int t0 = 0, t1 = 1, t2 = 1;
    for (int i = 0; i < n; i++) {
        int nt = t0 + t1 + t2;
        t0 = t1; t1 = t2; t2 = nt;
    }
    return t0;
}

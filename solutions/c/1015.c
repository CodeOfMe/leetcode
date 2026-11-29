// 1015. Smallest Integer Divisible by K
#include "common.h"

// 找最短全 1 序列长度使其能被 K 整除。
// Python 用 used 集合做环检测；这里用鸽笼原理等价改写：
// 余数取值范围 [0,K)，若中途重复则必然进入循环永不归零，跑满 K 步仍未归零即返回 -1。
int smallestRepunitDivByK(int K) {
    int mod = 1 % K, cnt = 1;
    while (mod && cnt <= K) {
        // mod*10+1 在 K 接近 1e9 时会超出 int32，用 long long 承接
        mod = (int)(((long long)mod * 10 + 1) % K);
        cnt += 1;
    }
    return mod == 0 ? cnt : -1;
}

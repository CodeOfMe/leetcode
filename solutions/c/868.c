// 868. Binary Gap
#include "common.h"

// 计算二进制表示中相邻两个 1 之间的最大距离（按 MSB 优先遍历，与 Python bin 一致）
int binaryGap(int N) {
    // 先求 N 的二进制位数
    int bits = 0, t = N;
    while (t > 0) { bits++; t >>= 1; }
    int pre = 0, dist = 0;
    for (int i = 0; i < bits; i++) {
        // 取从最高位起第 i 位（索引 i 与 Python bin 字符串下标对应）
        int bit = (N >> (bits - 1 - i)) & 1;
        if (bit == 1) {
            if (i - pre > dist) dist = i - pre; // 与上一个 1 的距离
            pre = i;
        }
    }
    return dist;
}

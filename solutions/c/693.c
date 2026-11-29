// 693. Binary Number with Alternating Bits
#include "common.h"

// 检查 n 的二进制相邻位是否都不同：n ^ (n>>1) 应全为 1。
bool hasAlternatingBits(int n) {
    long long x = (long long)n ^ ((long long)n >> 1);   // 相邻位异或后的结果
    return (x & (x + 1)) == 0;                          // 全 1 时加 1 进位后为 0
}

// 869. Reordered Power of 2
#include "common.h"

// 统计一个非负整数的各位数字计数
static void digit_count(int x, int cnt[10]) {
    for (int i = 0; i < 10; i++) cnt[i] = 0;
    if (x == 0) { cnt[0] = 1; return; }
    while (x > 0) { cnt[x % 10]++; x /= 10; }
}

// 判断 N 重排数字后能否成为 2 的幂：与某个 2^c (c<32) 的数字计数相同即可
bool reorderedPowerOf2(int N) {
    int target[10];
    digit_count(N, target);
    for (int c = 0; c < 32; c++) {
        int p = 1 << c; // 2^c
        int pc[10];
        digit_count(p, pc);
        bool eq = true;
        for (int d = 0; d < 10; d++) if (pc[d] != target[d]) { eq = false; break; }
        if (eq) return true;
    }
    return false;
}

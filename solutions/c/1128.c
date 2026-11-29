// 1128. Number of Equivalent Domino Pairs
#include "common.h"

// 对每个多米诺骨牌排序后计数（对应 Counter(tuple(sorted(d)))），
// 等价对数 = sum(v*(v-1)/2)。骨牌值 1..9，用 key = a*10+b 直接计数。
int numEquivDominoPairs(int** dominoes, int dominoesSize, int* dominoesColSize) {
    int cnt[100];
    memset(cnt, 0, sizeof(cnt));
    for (int i = 0; i < dominoesSize; i++) {
        int a = dominoes[i][0], b = dominoes[i][1];
        if (a > b) { int t = a; a = b; b = t; } // sorted
        cnt[a * 10 + b]++;
    }
    long long res = 0;
    for (int k = 0; k < 100; k++) res += (long long)cnt[k] * (cnt[k] - 1) / 2;
    return (int)res;
}

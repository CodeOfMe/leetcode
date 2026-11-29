// 1027. Longest Arithmetic Subsequence
#include "common.h"

// dp[(diff+10000)*ASize + j] 表示以 A[j] 结尾、公差为 diff 的最长等差子序列长度
// （不含首项，故最后 +1）。A[i] 在 [0,10000]，diff 在 [-10000,10000]。
// 动态 calloc 零初始化对应 Python 的 defaultdict(int)，并在结束时释放，避免多次调用残留。
int longestArithSeqLength(int* A, int ASize) {
    int best = 0;
    int* dp = (int*)calloc((size_t)20001 * (ASize > 0 ? ASize : 1), sizeof(int));
    for (int i = 0; i < ASize; i++) {
        for (int j = i + 1; j < ASize; j++) {
            int d = A[j] - A[i] + 10000;
            int cand = dp[(size_t)d * ASize + i] + 1;
            int* cell = &dp[(size_t)d * ASize + j];
            if (cand > *cell) *cell = cand;
            if (*cell > best) best = *cell;
        }
    }
    free(dp);
    return best + 1;
}

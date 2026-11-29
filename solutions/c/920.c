// 920. Number of Music Playlists
#include "common.h"

static const long long MOD = 1000000007LL;
static int gN, gK;
static long long* memo;     // (L+1)*(N+1) 的记忆化表，-1 表示未计算
static int gNcols;

static long long dp(int i, int j) {
    if (i == 0) return 1;           // 与 Python 一致：i 为 0 时返回 1
    long long* cell = &memo[(long long)i * gNcols + j];
    if (*cell != -1) return *cell;
    long long mj = (j - gK) > 0 ? (j - gK) : 0;   // max(j-K, 0)
    long long r = (dp(i - 1, j - 1) * (gN - j + 1) + dp(i - 1, j) * mj) % MOD;
    *cell = r;
    return r;
}

int numMusicPlaylists(int N, int L, int K) {
    gN = N; gK = K; gNcols = N + 1;
    memo = (long long*)malloc(sizeof(long long) * (long long)(L + 1) * (N + 1));
    for (long long i = 0; i < (long long)(L + 1) * (N + 1); i++) memo[i] = -1;
    int ans = (int)dp(L, N);
    free(memo);
    return ans;
}

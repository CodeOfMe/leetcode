// 920. Number of Music Playlists
#include "common.h"
class Solution {
public:
    static const long long MOD = 1000000007LL;
    int N, K, Ncols;
    vector<vector<long long>> memo;   // 记忆化表，-1 表示未计算

    int numMusicPlaylists(int N, int L, int K) {
        this->N = N; this->K = K; this->Ncols = N + 1;
        memo.assign(L + 1, vector<long long>(N + 1, -1));
        return (int)dp(L, N);
    }

    long long dp(int i, int j) {
        if (i == 0) return 1;         // 与 Python 一致：i 为 0 时返回 1
        if (memo[i][j] != -1) return memo[i][j];
        long long mj = max(j - K, 0);
        long long r = (dp(i - 1, j - 1) * (N - j + 1) + dp(i - 1, j) * mj) % MOD;
        return memo[i][j] = r;
    }
};

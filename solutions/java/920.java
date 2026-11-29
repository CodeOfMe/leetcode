// 920. Number of Music Playlists
import java.util.*;
class Solution {
    static final long MOD = 1000000007L;
    int N, K, Ncols;
    long[][] memo;   // 记忆化表，-1 表示未计算

    public int numMusicPlaylists(int N, int L, int K) {
        this.N = N; this.K = K; this.Ncols = N + 1;
        memo = new long[L + 1][N + 1];
        for (long[] row : memo) Arrays.fill(row, -1);
        return (int) dp(L, N);
    }

    long dp(int i, int j) {
        if (i == 0) return 1;        // 与 Python 一致：i 为 0 时返回 1
        if (memo[i][j] != -1) return memo[i][j];
        long mj = Math.max(j - K, 0);
        long r = (dp(i - 1, j - 1) * (N - j + 1) + dp(i - 1, j) * mj) % MOD;
        return memo[i][j] = r;
    }
}

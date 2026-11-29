// 1140. Stone Game II
import java.util.*;
class Solution {
    int[] A;
    int N;
    int[][] memo;

    // dp(i,m)：当前玩家从 i 起、最多可拿 2m 堆时能拿到的最大分数
    int dp(int i, int m) {
        if (i + 2 * m >= N) return A[i]; // 可全拿
        if (memo[i][m] != -1) return memo[i][m];
        int best = Integer.MAX_VALUE; // 对手的最小得分
        for (int x = 1; x <= 2 * m; x++)
            best = Math.min(best, dp(i + x, Math.max(m, x)));
        return memo[i][m] = A[i] - best;
    }

    public int stoneGameII(int[] stones) {
        A = stones;
        N = A.length;
        memo = new int[N][N];
        for (int[] row : memo) Arrays.fill(row, -1);
        for (int i = N - 2; i >= 0; i--) A[i] += A[i + 1]; // 后缀和
        return dp(0, 1);
    }
}

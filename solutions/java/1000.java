// 1000. 合并 K 堆石子的最小成本 (Minimum Cost to Merge Stones)
import java.util.*;

class Solution {
    private int K;
    private int[] prefix;
    private int[][] memo;

    // 区间 [i, j] 合并的最小代价
    private int dp(int i, int j) {
        if (j - i + 1 < K) return 0; // 区间长度小于 K，无需合并
        if (memo[i][j] != -1) return memo[i][j];

        int res = Integer.MAX_VALUE;
        // 枚举分割点，步长 K-1，模拟把区间分成 K 段
        for (int mid = i; mid < j; mid += K - 1)
            res = Math.min(res, dp(i, mid) + dp(mid + 1, j));
        // 若当前区间可被完全合并成一堆，则加上区间总和
        if ((j - i) % (K - 1) == 0)
            res += prefix[j + 1] - prefix[i];
        return memo[i][j] = res;
    }

    public int mergeStones(int[] stones, int k) {
        int n = stones.length;
        K = k;
        if ((n - 1) % (K - 1) != 0) return -1; // 无法合并为一堆

        prefix = new int[n + 1];
        for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + stones[i];

        memo = new int[n][n];
        for (int[] row : memo) Arrays.fill(row, -1);
        return dp(0, n - 1);
    }
}

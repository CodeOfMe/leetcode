// 576. Out of Boundary Paths
import java.util.*;

class Solution {
    private static final long MOD = 1000000007L;
    private int m, n, maxMove;
    private HashMap<Long, Integer> memo;

    // 在给定步数内从 (i,j) 出发到达边界的方案数（记忆化搜索）
    private int dfs(int i, int j, int k) {
        boolean out = (i < 0 || j < 0 || i >= m || j >= n);
        if (k >= 0 && out) return 1; // 越界且步数未用尽，记一次成功
        if (k < 0) return 0;         // 步数用尽仍未越界

        long key = ((long) i * n + j) * (maxMove + 1) + k;
        if (memo.containsKey(key)) return memo.get(key);

        long res = 0;
        res += dfs(i + 1, j, k - 1);
        res += dfs(i - 1, j, k - 1);
        res += dfs(i, j + 1, k - 1);
        res += dfs(i, j - 1, k - 1);
        res %= MOD;
        memo.put(key, (int) res);
        return (int) res;
    }

    public int findPaths(int m, int n, int N, int i, int j) {
        this.m = m; this.n = n; this.maxMove = N;
        this.memo = new HashMap<>();
        return dfs(i, j, N);
    }
}

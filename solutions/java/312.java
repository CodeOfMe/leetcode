// 312. Burst Balloons
import java.util.*;
class Solution {
    private int[] arr;
    private int[][] memo;

    public int maxCoins(int[] nums) {
        // Initialize the memo and the expanded array: pad 1 at both ends and remove 0s
        List<Integer> v = new ArrayList<>();
        v.add(1);
        for (int x : nums) if (x != 0) v.add(x);
        v.add(1);
        int n = v.size();
        arr = new int[n];
        for (int i = 0; i < n; i++) arr[i] = v.get(i);
        memo = new int[n][n];
        for (int[] row : memo) Arrays.fill(row, -1);

        // Call DFS to enumerate all cases of bursting from the first balloon to the last
        return dfs(0, n - 1);
    }

    // Interval DP: the maximum coins from bursting all balloons strictly between l and r
    private int dfs(int l, int r) {
        // Base case: with only two elements there is no balloon to burst
        if (r - l == 1) return 0;

        // If the subproblem hasn't been solved, try all possible pivot points and record into the memo
        if (memo[l][r] == -1) {
            int best = 0;
            for (int i = l + 1; i < r; i++)
                best = Math.max(best, arr[l] * arr[i] * arr[r] + dfs(l, i) + dfs(i, r));
            memo[l][r] = best;
        }
        return memo[l][r];
    }
}

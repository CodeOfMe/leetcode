// 960. Delete Columns to Make Sorted III
import java.util.*;
class Solution {
    public int minDeletionSize(String[] A) {
        int m = A.length, n = A[0].length();
        int[] dp = new int[n];
        Arrays.fill(dp, 1);              // 每列至少保留 1
        // 求可保留列的最长递增子序列（列间逐行非降）
        for (int j = 1; j < n; j++)
            for (int i = 0; i < j; i++) {
                boolean ok = true;
                for (int k = 0; k < m; k++) if (A[k].charAt(i) > A[k].charAt(j)) { ok = false; break; }
                if (ok) dp[j] = Math.max(dp[j], dp[i] + 1);
            }
        int mx = 0;
        for (int v : dp) mx = Math.max(mx, v);
        return n - mx;
    }
}

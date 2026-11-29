// 1043. Partition Array for Maximum Sum
import java.util.*;

class Solution {
    public int maxSumAfterPartitioning(int[] A, int K) {
        int N = A.length;
        int[] dp = new int[N + K];
        for (int i = 0; i < N; i++) {
            int curMax = 0;
            for (int k = 1; k <= K && k <= i + 1; k++) {
                curMax = Math.max(curMax, A[i - k + 1]);
                int prev = (i - k >= 0) ? dp[i - k] : 0; // Python dp[-1]=0
                dp[i] = Math.max(dp[i], prev + curMax * k);
            }
        }
        return dp[N - 1];
    }
}

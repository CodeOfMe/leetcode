// 1049. Last Stone Weight II
import java.util.*;

class Solution {
    // 子集和可达集合 DP，dp |= {a+i}；答案 min |sum - 2*i|。
    public int lastStoneWeightII(int[] A) {
        int sumA = 0;
        for (int v : A) sumA += v;
        boolean[] dp = new boolean[sumA + 1];
        dp[0] = true;
        int reachable = 0;
        for (int a : A) {
            for (int i = reachable; i >= 0; i--)
                if (dp[i]) dp[i + a] = true;
            reachable += a;
        }
        int ans = sumA;
        for (int i = 0; i <= sumA; i++)
            if (dp[i]) ans = Math.min(ans, Math.abs(sumA - 2 * i));
        return ans;
    }
}

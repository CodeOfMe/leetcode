// 1155. Number of Dice Rolls With Target Sum
import java.util.*;
class Solution {
    // dp[i][j] 表示用 i 个骰子凑出和 j 的方案数
    public int numRollsToTarget(int d, int f, int target) {
        final long mod = 1000000007L;
        long[][] dp = new long[d + 1][target + 1];
        dp[0][0] = 1; // 0 个骰子得到和 0 的唯一方案
        for (int numDice = 1; numDice <= d; numDice++) {
            for (int face = 1; face <= f; face++) {
                for (int sumVal = 0; sumVal + face <= target; sumVal++) {
                    dp[numDice][sumVal + face] += dp[numDice - 1][sumVal];
                    dp[numDice][sumVal + face] %= mod;
                }
            }
        }
        return (int) dp[d][target];
    }
}

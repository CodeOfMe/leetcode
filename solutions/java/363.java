// 363. 矩形区域不超过 K 的最大数值和
import java.util.*;

class Solution {
    // 列压缩成一维 + 前缀和 + 有序结构(TreeSet)，忠实还原 Python 的 bisect 思路
    public int maxSumSubmatrix(int[][] matrix, int k) {
        final long INF = (1L << 60);
        int rows = matrix.length, cols = matrix[0].length;
        long mxTotal = -INF;
        for (int l = 0; l < cols; l++) {
            long[] dp = new long[rows];
            for (int r = l; r < cols; r++) {
                for (int i = 0; i < rows; i++) dp[i] += matrix[i][r];
                TreeSet<Long> sums = new TreeSet<>();
                sums.add(INF);                       // 哨兵，等价 Python 的 +inf
                long cur = 0, mx = -INF;
                for (int i = 0; i < rows; i++) {
                    sums.add(cur);
                    cur += dp[i];
                    long v = sums.ceiling(cur - k);  // 首个 >= cur-k 的前缀和
                    long cand = (v == INF) ? -INF : cur - v;
                    if (cand > mx) mx = cand;
                }
                if (mx > mxTotal) mxTotal = mx;
            }
        }
        return (int) mxTotal;
    }
}

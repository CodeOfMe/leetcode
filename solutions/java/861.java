// 861. Score After Flipping Matrix
import java.util.*;
class Solution {
    // 计算矩阵的最大可能分数：先把首列翻成全 1，再逐列取多数
    public int matrixScore(int[][] A) {
        // 根据第一列翻转行，使首列全为 1
        for (int[] row : A) {
            if (row[0] == 0) {
                for (int i = 0; i < row.length; i++) row[i] = 1 - row[i];
            }
        }
        int m = A.length, n = A[0].length, sm = 0;
        // 每列取 1 与 0 的多数乘以位权累加
        for (int c = 0; c < n; c++) {
            int cnt = 0;
            for (int r = 0; r < m; r++) cnt += A[r][c];
            sm += Math.max(cnt, m - cnt) * (1 << (n - c - 1));
        }
        return sm;
    }
}

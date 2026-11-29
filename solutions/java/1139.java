// 1139. Largest 1-Bordered Square
import java.util.*;
class Solution {
    public int largest1BorderedSquare(int[][] A) {
        int m = A.length, n = A[0].length;
        int[][] top = new int[m][n], left = new int[m][n]; // 辅助数组预处理
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                top[i][j] = A[i][j];
                left[i][j] = A[i][j];
            }
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (A[i][j] != 0) {
                    if (i > 0) top[i][j] = top[i - 1][j] + 1;   // 上方连续 1
                    if (j > 0) left[i][j] = left[i][j - 1] + 1; // 左方连续 1
                }
        // 倒序枚举边长 r，检查四条边是否都 >= r
        for (int r = Math.min(m, n); r >= 1; r--)
            for (int i = 0; i <= m - r; i++)
                for (int j = 0; j <= n - r; j++)
                    if (Math.min(Math.min(top[i + r - 1][j], top[i + r - 1][j + r - 1]),
                                 Math.min(left[i][j + r - 1], left[i + r - 1][j + r - 1])) >= r)
                        return r * r;
        return 0;
    }
}

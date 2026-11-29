// 1252. Cells with Odd Values in a Matrix
import java.util.*;
class Solution {
    // 统计每行每列被 increment 次数；格子 (i,j) 改 row[i]+col[j] 次，奇数即计数
    public int oddCells(int n, int m, int[][] indices) {
        int[] row = new int[n], col = new int[m];
        for (int[] v : indices) { row[v[0]]++; col[v[1]]++; }
        int ans = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                ans += (row[i] + col[j]) % 2;
        return ans;
    }
}

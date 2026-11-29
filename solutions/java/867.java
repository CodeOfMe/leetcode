// 867. Transpose Matrix
import java.util.*;
class Solution {
    // 矩阵转置：外层遍历列 j，内层遍历行 i，out[j][i] = A[i][j]
    public int[][] transpose(int[][] A) {
        int m = A.length, n = A[0].length;
        int[][] out = new int[n][m];
        for (int j = 0; j < n; j++)
            for (int i = 0; i < m; i++)
                out[j][i] = A[i][j];
        return out;
    }
}

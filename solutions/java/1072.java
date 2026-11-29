// 1072. Flip Columns For Maximum Number of Equal Rows
import java.util.*;
class Solution {
    // 计算在矩阵中通过翻转列操作可以使得相同的最大行数
    public int maxEqualRowsAfterFlips(int[][] matrix) {
        int res = 0;
        // 遍历每一行
        for (int[] row : matrix) {
            // 获取当前行的反向序列
            int[] inv = new int[row.length];
            for (int c = 0; c < row.length; c++) inv[c] = 1 - row[c];
            // 检查当前行及其反转行在矩阵中出现的次数，并更新最大值
            int cnt = 0;
            for (int[] r : matrix)
                if (Arrays.equals(r, row) || Arrays.equals(r, inv)) cnt++;
            res = Math.max(res, cnt);
        }
        return res;
    }
}

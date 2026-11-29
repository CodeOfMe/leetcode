// 498. Diagonal Traverse
import java.util.*;
class Solution {
    public int[] findDiagonalOrder(int[][] mat) {
        // 双指针模拟对角线遍历，方向 d 控制转折。
        int n = mat.length;
        int m = (n > 0) ? mat[0].length : 0;
        List<Integer> res = new ArrayList<>();
        int i = 0, j = 0, d = 1;
        while (i < n && j < m) {
            res.add(mat[i][j]);
            if ((j + 1 < m && (i == 0 && d == 1)) || (i == n - 1 && d == -1)) {
                j += 1; d = -d;
            } else if ((i + 1 < n && (j == 0 && d == -1)) || (j == m - 1 && d == 1)) {
                i += 1; d = -d;
            } else if (d == 1) {
                i -= 1; j += 1;
            } else {
                i += 1; j -= 1;
            }
        }
        int[] out = new int[res.size()];
        for (int k = 0; k < out.length; k++) out[k] = res.get(k);
        return out;
    }
}

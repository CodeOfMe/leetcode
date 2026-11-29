// 832. Flipping an Image
import java.util.*;
class Solution {
    public int[][] flipAndInvertImage(int[][] A) {
        // 每行先水平翻转再逐位取反（1-x）
        for (int[] row : A) {
            int n = row.length;
            for (int i = 0; i < n / 2; i++) {
                int t = row[i]; row[i] = row[n - 1 - i]; row[n - 1 - i] = t;
            }
            for (int i = 0; i < n; i++) row[i] = 1 - row[i];
        }
        return A;
    }
}

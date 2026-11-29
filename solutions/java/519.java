// 519. Random Flip Matrix
import java.util.*;
class Solution {
    // 在 n_rows x n_cols 的矩阵中随机返回一个未使用的位置，reset 清空已用集合。
    // 忠实还原 Python：反复随机取 (r,c)，直到该位置未被使用（拒绝采样）。
    int rows, cols;
    Set<Integer> used = new HashSet<>();   // 已用位置编码为 r*cols + c

    public Solution(int n_rows, int n_cols) {
        rows = n_rows;
        cols = n_cols;
    }

    public int[] flip() {
        while (true) {
            int r = (int)(Math.random() * rows);   // 随机行号（0-based）
            int c = (int)(Math.random() * cols);   // 随机列号（0-based）
            int code = r * cols + c;
            if (!used.contains(code)) {
                used.add(code);   // 标记为已用
                return new int[]{r, c};
            }
        }
    }

    public void reset() {
        used.clear();   // 清空已用集合
    }
}

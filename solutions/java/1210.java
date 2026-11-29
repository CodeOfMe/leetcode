// 1210. Minimum Moves to Reach Target with Rotations
import java.util.*;
class Solution {
    // 状态 (i, j, hv)：蛇头在 (i,j)。hv=0 水平（占 (i,j-1),(i,j)），hv=1 竖直（占 (i-1,j),(i,j)）
    // BFS 逐层扩展，记录已访问状态
    public int minimumMoves(int[][] grid) {
        int n = grid.length;
        boolean[] seen = new boolean[n * n * 2];
        List<int[]> q = new ArrayList<>();
        q.add(new int[]{0, 1, 0}); // 初始：水平，头在 (0,1)
        seen[(0 * n + 1) * 2 + 0] = true;
        int move = 0;
        while (!q.isEmpty()) {
            List<int[]> nw = new ArrayList<>();
            for (int[] st : q) {
                int i = st[0], j = st[1], hv = st[2];
                // 到达终点且水平
                if (i == n - 1 && j == n - 1 && hv == 0) return move;
                if (hv == 1) {
                    // 竖直：向下平移
                    if (i < n - 1 && grid[i + 1][j] == 0) {
                        int k = (i + 1) * n * 2 + j * 2 + 1;
                        if (!seen[k]) { seen[k] = true; nw.add(new int[]{i + 1, j, 1}); }
                    }
                    // 竖直：向右平移 + 旋转成水平
                    if (j + 1 < n && grid[i][j + 1] == 0 && grid[i - 1][j + 1] == 0) {
                        int k1 = (i * n + j + 1) * 2 + 1;
                        if (!seen[k1]) { seen[k1] = true; nw.add(new int[]{i, j + 1, 1}); }
                        int k0 = ((i - 1) * n + j + 1) * 2 + 0;
                        if (!seen[k0]) { seen[k0] = true; nw.add(new int[]{i - 1, j + 1, 0}); }
                    }
                } else {
                    // 水平：向右平移
                    if (j + 1 < n && grid[i][j + 1] == 0) {
                        int k = (i * n + j + 1) * 2 + 0;
                        if (!seen[k]) { seen[k] = true; nw.add(new int[]{i, j + 1, 0}); }
                    }
                    // 水平：向下平移 + 旋转成竖直
                    if (i + 1 < n && grid[i + 1][j] == 0 && grid[i + 1][j - 1] == 0) {
                        int k0 = ((i + 1) * n + j) * 2 + 0;
                        if (!seen[k0]) { seen[k0] = true; nw.add(new int[]{i + 1, j, 0}); }
                        int k1 = ((i + 1) * n + j - 1) * 2 + 1;
                        if (!seen[k1]) { seen[k1] = true; nw.add(new int[]{i + 1, j - 1, 1}); }
                    }
                }
            }
            q = nw;
            move++;
        }
        return -1;
    }
}

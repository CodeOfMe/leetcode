// 1030. Matrix Cells in Distance Order
import java.util.*;

class Solution {
    // 从 (r0,c0) 做逐层 BFS，天然按曼哈顿距离不递减输出。
    public int[][] allCellsDistOrder(int R, int C, int r0, int c0) {
        List<int[]> res = new ArrayList<>();
        boolean[][] seen = new boolean[R][C];
        List<int[]> bfs = new ArrayList<>();
        bfs.add(new int[]{r0, c0});
        seen[r0][c0] = true;

        while (!bfs.isEmpty()) {
            res.addAll(bfs);                       // 当前层加入结果
            List<int[]> next = new ArrayList<>();
            for (int[] cell : bfs) {
                int i = cell[0], j = cell[1];
                int[] di = {i - 1, i + 1, i, i};
                int[] dj = {j, j, j + 1, j - 1};   // 与 Python 同序：上、下、右、左
                for (int k = 0; k < 4; k++) {
                    int x = di[k], y = dj[k];
                    if (x >= 0 && x < R && y >= 0 && y < C && !seen[x][y]) {
                        seen[x][y] = true;
                        next.add(new int[]{x, y});
                    }
                }
            }
            bfs = next;
        }

        return res.toArray(new int[res.size()][]);
    }
}

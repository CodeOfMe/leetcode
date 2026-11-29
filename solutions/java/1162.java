// 1162. As Far from Land as Possible
import java.util.*;
class Solution {
    public int maxDistance(int[][] grid) {
        int n = grid.length;
        // q 存当前层(编码 i*n+j)，逐层扩散，与 Python 一致
        List<Integer> q = new ArrayList<>();
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == 1) q.add(i * n + j);
        int d = -1;
        int[][] dirs = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        while (!q.isEmpty() && q.size() != n * n) {
            List<Integer> Q = new ArrayList<>();
            for (int cur : q) {
                int i = cur / n, j = cur % n;
                for (int k = 0; k < 4; k++) {
                    int x = i + dirs[k][0], y = j + dirs[k][1];
                    if (x >= 0 && x < n && y >= 0 && y < n && grid[x][y] == 0) {
                        grid[x][y] = 1;
                        Q.add(x * n + y);
                    }
                }
            }
            q = Q;
            d += 1;
        }
        return d;
    }
}

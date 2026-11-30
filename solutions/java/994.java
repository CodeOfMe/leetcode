// 994. Rotting Oranges
import java.util.*;
class Solution {
    public int orangesRotting(int[][] grid) {
        // 多源 BFS 模拟腐烂传播，每轮把相邻新鲜橘子感染，时间 +1。
        int m = grid.length, n = grid[0].length;
        Queue<int[]> bfs = new ArrayDeque<>();
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == 2) bfs.offer(new int[]{i, j});

        int t = 0;
        int[][] dirs = {{-1,0},{1,0},{0,-1},{0,1}};
        while (!bfs.isEmpty()) {
            int sz = bfs.size(), cnt = 0;
            for (int c = 0; c < sz; c++) {
                int[] cur = bfs.poll();
                for (int[] d : dirs) {
                    int x = cur[0] + d[0], y = cur[1] + d[1];
                    if (x >= 0 && x < m && y >= 0 && y < n && grid[x][y] == 1) {
                        grid[x][y] = 2;
                        bfs.offer(new int[]{x, y});
                        cnt++;
                    }
                }
            }
            if (cnt > 0) t++;
        }

        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == 1) return -1;
        return t;
    }
}

// 934. Shortest Bridge
import java.util.*;
class Solution {
    // 先把第一个岛屿 DFS 染成 -1 并入队，再 BFS 向外扩散直到碰到第二个岛屿。
    int[][] A;
    int n;
    List<int[]> q;

    void dfs(int i, int j) {
        A[i][j] = -1;
        q.add(new int[]{i, j});
        int[] dx = {-1, 1, 0, 0}, dy = {0, 0, -1, 1};
        for (int k = 0; k < 4; k++) {
            int x = i + dx[k], y = j + dy[k];
            if (x >= 0 && x < n && y >= 0 && y < n && A[x][y] == 1) dfs(x, y);
        }
    }

    public int shortestBridge(int[][] grid) {
        A = grid; n = grid.length;
        q = new ArrayList<>();
        boolean found = false;
        for (int i = 0; i < n && !found; i++)
            for (int j = 0; j < n && !found; j++)
                if (grid[i][j] != 0) { dfs(i, j); found = true; }
        int step = 0;
        int[] dx = {-1, 1, 0, 0}, dy = {0, 0, -1, 1};
        while (true) {
            List<int[]> nw = new ArrayList<>();
            for (int[] c : q) {
                int i = c[0], j = c[1];
                for (int k = 0; k < 4; k++) {
                    int x = i + dx[k], y = j + dy[k];
                    if (x >= 0 && x < n && y >= 0 && y < n) {
                        if (A[x][y] == 1) return step;
                        else if (A[x][y] == 0) { A[x][y] = -1; nw.add(new int[]{x, y}); }
                    }
                }
            }
            step++;
            q = nw;
        }
    }
}

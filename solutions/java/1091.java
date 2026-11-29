// 1091. Shortest Path in Binary Matrix
import java.util.*;
class Solution {
    // 返回从左上角到右下角的最短路径长度（8 方向），如果无解返回 -1
    public int shortestPathBinaryMatrix(int[][] grid) {
        int n = grid.length;
        // 起点为障碍物直接返回 -1
        if (grid[0][0] == 1) return -1;
        if (n == 1) return 1; // 起点即终点

        List<int[]> bfs = new ArrayList<>();
        bfs.add(new int[]{0, 0}); // 初始化 BFS 队列
        int cnt = 1;              // 记录路径长度
        boolean[][] seen = new boolean[n][n];
        seen[0][0] = true;        // 已访问集合

        int[] dx = {-1, 1, 0, 0, -1, 1, -1, 1};
        int[] dy = {0, 0, -1, 1, -1, 1, 1, -1};

        while (!bfs.isEmpty()) {
            List<int[]> newq = new ArrayList<>(); // 新的一轮可扩展结点列表
            for (int[] p : bfs) {
                for (int d = 0; d < 8; d++) {
                    int x = p[0] + dx[d], y = p[1] + dy[d];
                    // 检查新结点的合法性
                    if (x >= 0 && x < n && y >= 0 && y < n && !seen[x][y] && grid[x][y] == 0) {
                        // 如果到达终点，返回路径长度
                        if (x == n - 1 && y == n - 1) return cnt + 1;
                        newq.add(new int[]{x, y});
                        seen[x][y] = true; // 记录已访问
                    }
                }
            }
            cnt += 1; // 更新步数
            bfs = newq; // 移动到下一轮的可扩展结点列表
        }
        return -1; // 未找到路径
    }
}

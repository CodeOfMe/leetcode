// 803. Bricks Falling When Hit
import java.util.*;
class Solution {
    int m, n;
    int[][] grid;

    public int[] hitBricks(int[][] grid, int[][] hits) {
        this.grid = grid;
        m = grid.length;
        n = grid[0].length;
        int[] ret = new int[hits.length];

        // 标记每个被击中位置（先把砖块去掉）
        for (int[] h : hits) {
            grid[h[0]][h[1]] -= 1;
        }
        // 得到所有 hits 完成后的网格，从顶行出发标记所有与顶部相连的砖块
        for (int j = 0; j < n; j++) {
            dfs(0, j);
        }
        // 逆序加回每个被击中的砖块，统计新连接的砖块数量
        for (int k = hits.length - 1; k >= 0; k--) {
            int i = hits[k][0], j = hits[k][1];
            grid[i][j] += 1;
            if (grid[i][j] == 1 && isConnected(i, j)) {
                ret[k] = dfs(i, j) - 1;
            }
        }
        return ret;
    }

    // DFS 标记与顶部相连的砖块（置为 2），返回连通分量大小
    private int dfs(int i, int j) {
        if (!(0 <= i && i < m && 0 <= j && j < n) || grid[i][j] != 1) {
            return 0;
        }
        grid[i][j] = 2;
        return 1 + dfs(i - 1, j) + dfs(i + 1, j) + dfs(i, j - 1) + dfs(i, j + 1);
    }

    // 判断 (i, j) 是否与不掉落（已连接到顶部）的砖块相邻，或位于顶行
    private boolean isConnected(int i, int j) {
        if (i == 0) return true;
        if (i - 1 >= 0 && i - 1 < m && j >= 0 && j < n && grid[i - 1][j] == 2) return true;
        if (i + 1 >= 0 && i + 1 < m && j >= 0 && j < n && grid[i + 1][j] == 2) return true;
        if (i >= 0 && i < m && j - 1 >= 0 && j - 1 < n && grid[i][j - 1] == 2) return true;
        if (i >= 0 && i < m && j + 1 >= 0 && j + 1 < n && grid[i][j + 1] == 2) return true;
        return false;
    }
}

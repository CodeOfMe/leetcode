// 200. Number of Islands
class Solution {
    private int n, m;
    private char[][] g;

    // 使用深度优先搜索探索岛屿：把访问过的 '1' 标记为 'x'
    private void explore(int i, int j) {
        g[i][j] = 'x';
        if (i > 0 && g[i - 1][j] == '1') explore(i - 1, j);
        if (j > 0 && g[i][j - 1] == '1') explore(i, j - 1);
        if (i + 1 < n && g[i + 1][j] == '1') explore(i + 1, j);
        if (j + 1 < m && g[i][j + 1] == '1') explore(i, j + 1);
    }

    // 计算给定二维网格中岛屿的数量
    public int numIslands(char[][] grid) {
        if (grid.length == 0) return 0;
        n = grid.length;
        m = grid[0].length;
        g = grid;
        int res = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (grid[i][j] == '1') { explore(i, j); res += 1; }
        return res;
    }
}

// 417. Pacific Atlantic Water Flow
import java.util.*;
class Solution {
    // 从太平洋/大西洋边界出发做 DFS：水能从某格流向海洋，当且仅当存在一条非递减路径通向边界。
    // pac/atl 分别记录能流入太平洋/大西洋的格子，交集即为答案。
    private int[][] h;
    private int m, n;

    public List<List<Integer>> pacificAtlantic(int[][] heights) {
        m = heights.length;
        if (m == 0 || heights[0].length == 0) return new ArrayList<>();
        n = heights[0].length;
        h = heights;

        boolean[][] pac = new boolean[m][n];
        boolean[][] atl = new boolean[m][n];

        // 从边界出发标记可达海洋的格子
        for (int i = 0; i < m; i++) {
            if (!pac[i][0]) explore(i, 0, pac);            // 左边界（太平洋）
            if (!atl[m - 1][i]) explore(m - 1, i, atl);    // 下边界（大西洋）
        }
        for (int j = 0; j < n; j++) {
            if (!pac[0][j]) explore(0, j, pac);            // 上边界（太平洋）
            if (!atl[j][n - 1]) explore(j, n - 1, atl);    // 右边界（大西洋）
        }

        List<List<Integer>> res = new ArrayList<>();
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (pac[i][j] && atl[i][j])
                    res.add(Arrays.asList(i, j));
        return res;
    }

    private void explore(int i, int j, boolean[][] ocean) {
        ocean[i][j] = true;
        if (i > 0 && !ocean[i - 1][j] && h[i - 1][j] >= h[i][j]) explore(i - 1, j, ocean);
        if (i + 1 < m && !ocean[i + 1][j] && h[i + 1][j] >= h[i][j]) explore(i + 1, j, ocean);
        if (j > 0 && !ocean[i][j - 1] && h[i][j - 1] >= h[i][j]) explore(i, j - 1, ocean);
        if (j + 1 < n && !ocean[i][j + 1] && h[i][j + 1] >= h[i][j]) explore(i, j + 1, ocean);
    }
}

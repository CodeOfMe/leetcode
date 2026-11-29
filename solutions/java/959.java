// 959. Regions Cut By Slashes
import java.util.*;
class Solution {
    int n, cnt;
    int[][][] mat = new int[32][32][4];
    String[] g;
    void dfs(int i, int j, int k) {
        if (!(i >= 0 && i < n && j >= 0 && j < n) || mat[i][j][k] != 0) return;
        char ch = g[i].charAt(j);
        if (ch == '\\') {                // 反斜杠：0,3 与 1,2 分组
            mat[i][j][0] = mat[i][j][1] = mat[i][j][2] = mat[i][j][3] = cnt;
            if (k == 1 || k == 2) { dfs(i, j + 1, 3); dfs(i + 1, j, 0); }
            else { dfs(i - 1, j, 2); dfs(i, j - 1, 1); }
        } else if (ch == '/') {         // 正斜杠：方向组合相反
            mat[i][j][0] = mat[i][j][1] = mat[i][j][2] = mat[i][j][3] = cnt;
            if (k == 0 || k == 3) { dfs(i, j + 1, 3); dfs(i + 1, j, 0); }
            else { dfs(i - 1, j, 2); dfs(i, j - 1, 1); }
        } else {                        // 空格：四块连通
            mat[i][j][0] = mat[i][j][1] = mat[i][j][2] = mat[i][j][3] = cnt;
            dfs(i - 1, j, 2); dfs(i, j + 1, 3); dfs(i + 1, j, 0); dfs(i, j - 1, 1);
        }
    }
    public int regionsBySlashes(String[] grid) {
        n = grid.length;
        g = grid;
        mat = new int[32][32][4];
        cnt = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                for (int k = 0; k < 4; k++)
                    if (mat[i][j][k] == 0) { cnt++; dfs(i, j, k); }
        return cnt;
    }
}

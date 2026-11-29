// 959. Regions Cut By Slashes
#include "common.h"
class Solution {
public:
    int n;
    int cnt;
    int mat[32][32][4];
    vector<string> g;
    void dfs(int i, int j, int k) {
        if (!(i >= 0 && i < n && j >= 0 && j < n) || mat[i][j][k]) return;
        char ch = g[i][j];
        if (ch == '\\') {                       // 反斜杠：0,3 与 1,2 分组
            mat[i][j][0] = mat[i][j][1] = mat[i][j][2] = mat[i][j][3] = cnt;
            if (k == 1 || k == 2) { dfs(i, j + 1, 3); dfs(i + 1, j, 0); }
            else { dfs(i - 1, j, 2); dfs(i, j - 1, 1); }
        } else if (ch == '/') {                 // 正斜杠：方向组合相反
            mat[i][j][0] = mat[i][j][1] = mat[i][j][2] = mat[i][j][3] = cnt;
            if (k == 0 || k == 3) { dfs(i, j + 1, 3); dfs(i + 1, j, 0); }
            else { dfs(i - 1, j, 2); dfs(i, j - 1, 1); }
        } else {                                // 空格：四块连通
            mat[i][j][0] = mat[i][j][1] = mat[i][j][2] = mat[i][j][3] = cnt;
            dfs(i - 1, j, 2); dfs(i, j + 1, 3); dfs(i + 1, j, 0); dfs(i, j - 1, 1);
        }
    }
    int regionsBySlashes(vector<string>& grid) {
        n = grid.size();
        g = grid;
        memset(mat, 0, sizeof(mat));
        cnt = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                for (int k = 0; k < 4; k++)
                    if (!mat[i][j][k]) { cnt++; dfs(i, j, k); }
        return cnt;
    }
};

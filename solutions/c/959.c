// 959. Regions Cut By Slashes
#include "common.h"

static int N;                 // 网格边长
static int mat[30][30][4];    // 每个格子 4 个三角形是否访问过
static int cnt;               // 当前区域编号
static char gcell[30][31];    // 处理后的网格字符（'\\' 存为 '*'，'/' 保留）

// i,j 格子第 k 个三角形做 DFS：0-上三角 1-左 2-右 3-下（依据本解法约定）
static void dfs(int i, int j, int k) {
    if (!(i >= 0 && i < N && j >= 0 && j < N) || mat[i][j][k]) return;
    char ch = gcell[i][j];
    if (ch == '\\' || ch == '*') {       // 反斜杠：0(左上两块)/3 与 1/2 分两组
        if (k == 1 || k == 2) {
            mat[i][j][0] = mat[i][j][1] = mat[i][j][2] = mat[i][j][3] = cnt;
            dfs(i, j + 1, 3); dfs(i + 1, j, 0);
        } else {
            mat[i][j][0] = mat[i][j][1] = mat[i][j][2] = mat[i][j][3] = cnt;
            dfs(i - 1, j, 2); dfs(i, j - 1, 1);
        }
    } else if (ch == '/') {               // 正斜杠：方向组合相反
        if (k == 0 || k == 3) {
            mat[i][j][0] = mat[i][j][1] = mat[i][j][2] = mat[i][j][3] = cnt;
            dfs(i, j + 1, 3); dfs(i + 1, j, 0);
        } else {
            mat[i][j][0] = mat[i][j][1] = mat[i][j][2] = mat[i][j][3] = cnt;
            dfs(i - 1, j, 2); dfs(i, j - 1, 1);
        }
    } else {                               // 空格：四块连通
        mat[i][j][0] = mat[i][j][1] = mat[i][j][2] = mat[i][j][3] = cnt;
        dfs(i - 1, j, 2); dfs(i, j + 1, 3); dfs(i + 1, j, 0); dfs(i, j - 1, 1);
    }
}

int regionsBySlashes(char** grid, int gridSize) {
    N = gridSize;
    for (int i = 0; i < N; i++) {
        strcpy(gcell[i], grid[i]);
        for (int j = 0; gcell[i][j]; j++) if (gcell[i][j] == '\\') gcell[i][j] = '*';
    }
    memset(mat, 0, sizeof(mat));
    cnt = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            for (int k = 0; k < 4; k++)
                if (!mat[i][j][k]) { cnt++; dfs(i, j, k); }
    return cnt;
}

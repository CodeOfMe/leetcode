// 79. Word Search
#include "common.h"

// 深度优先搜索辅助函数：从 (i,j) 出发匹配 word[k]，
// visited 标记已访问坐标（等价于 Python 里的坐标集合 q）。
static bool explore(char** board, char* word, int m, int n, int o,
                    int i, int j, int k, bool** visited) {
    // 四个方向：上、左、下、右
    const int dx[4] = {-1, 0, 1, 0};
    const int dy[4] = {0, -1, 0, 1};
    for (int d = 0; d < 4; d++) {
        int x = i + dx[d], y = j + dy[d];
        if (k >= o) return true;
        if (0 <= x && x < m && 0 <= y && y < n &&
            board[x][y] == word[k] && !visited[x][y]) {
            visited[x][y] = true;
            if (explore(board, word, m, n, o, x, y, k + 1, visited))
                return true;
            visited[x][y] = false;   // 回溯
        }
    }
    return false;
}

bool exist(char** board, int boardSize, int* boardColSize, char* word) {
    int m = boardSize;
    int n = (m > 0) ? boardColSize[0] : 0;
    int o = (int)strlen(word);
    if (o == 0) return true;
    bool** visited = (bool**)malloc(sizeof(bool*) * m);
    for (int i = 0; i < m; i++) {
        visited[i] = (bool*)calloc(n, sizeof(bool));
        for (int j = 0; j < n; j++) visited[i][j] = false;
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j] == word[0]) {
                visited[i][j] = true;
                if (explore(board, word, m, n, o, i, j, 1, visited)) {
                    for (int a = 0; a < m; a++) free(visited[a]);
                    free(visited);
                    return true;
                }
                visited[i][j] = false;
            }
        }
    }
    for (int a = 0; a < m; a++) free(visited[a]);
    free(visited);
    return false;
}

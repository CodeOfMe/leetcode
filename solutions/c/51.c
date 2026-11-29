// 51. N-Queens
#include "common.h"

// 用位掩码回溯，掩码位为 1 表示该位置仍可放置(与原 Python 的写法一致)。
// left_diag 对应主对角线 i+j，right_diag 对应副对角线 n-1+i-j。
static void dfs(int n, int i, int left_diag, int right_diag, int col,
                char** board, char**** out, int* cnt) {
    if (i == n) {
        // 收集一个解:复制 n 行棋盘
        char** sol = (char**)malloc(sizeof(char*) * n);
        for (int r = 0; r < n; r++) {
            sol[r] = (char*)malloc(n + 1);
            memcpy(sol[r], board[r], n + 1);
        }
        *out = (char***)realloc(*out, sizeof(char**) * (*cnt + 1));
        (*out)[*cnt] = sol;
        (*cnt)++;
        return;
    }
    for (int j = 0; j < n; j++) {
        if ((col & (1 << j)) && (left_diag & (1 << (i + j))) &&
            (right_diag & (1 << (n - 1 + i - j)))) {
            // 放置皇后并把对应位置标记为不可用(XOR 置 0)
            col ^= (1 << j);
            left_diag ^= (1 << (i + j));
            right_diag ^= (1 << (n - 1 + i - j));

            for (int c = 0; c < n; c++) board[i][c] = (c == j) ? 'Q' : '.';
            board[i][n] = '\0';
            dfs(n, i + 1, left_diag, right_diag, col, board, out, cnt);

            // 回溯:恢复掩码
            col ^= (1 << j);
            left_diag ^= (1 << (i + j));
            right_diag ^= (1 << (n - 1 + i - j));
        }
    }
}

char*** solveNQueens(int n, int* returnSize, int** returnColumnSizes) {
    char** board = (char**)malloc(sizeof(char*) * n);
    for (int r = 0; r < n; r++) board[r] = (char*)malloc(n + 1);
    char*** out = NULL;
    int cnt = 0;
    // 初始所有位置都可用
    dfs(n, 0, (1 << (2 * n)) - 1, (1 << (2 * n)) - 1, (1 << n) - 1, board, &out, &cnt);
    for (int r = 0; r < n; r++) free(board[r]);
    free(board);
    *returnSize = cnt;
    *returnColumnSizes = (int*)malloc(sizeof(int) * cnt);
    for (int i = 0; i < cnt; i++) (*returnColumnSizes)[i] = n;
    return out;
}

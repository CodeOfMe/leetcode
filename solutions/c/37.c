// 37. Sudoku Solver
#include "common.h"

// 行、列、宫掩码 + 待填位置列表，DFS 回溯求解
static int rowsM[9], colsM[9], tripM[9];
static int posR[81], posC[81], posN;
static char** g_board;

static bool dfs(void) {
    if (posN == 0) return true; // 全部填完

    int r = posR[0], c = posC[0]; // 总是填队首位置
    int t = (r / 3) * 3 + (c / 3);

    for (int d = 0; d < 9; d++) {
        int bit = 1 << d;
        if (!(rowsM[r] & bit) && !(colsM[c] & bit) && !(tripM[t] & bit)) {
            g_board[r][c] = (char)('1' + d);
            rowsM[r] |= bit; colsM[c] |= bit; tripM[t] |= bit;

            // 移除队首位置（左移）
            for (int k = 1; k < posN; k++) { posR[k - 1] = posR[k]; posC[k - 1] = posC[k]; }
            posN--;

            if (dfs()) return true;

            // 回溯：把位置重新放回队首
            posN++;
            for (int k = posN - 1; k > 0; k--) { posR[k] = posR[k - 1]; posC[k] = posC[k - 1]; }
            posR[0] = r; posC[0] = c;

            g_board[r][c] = '.';
            rowsM[r] &= ~bit; colsM[c] &= ~bit; tripM[t] &= ~bit;
        }
    }
    return false;
}

void solveSudoku(char** board, int boardSize, int* boardColSize) {
    (void)boardSize; (void)boardColSize;
    g_board = board;
    for (int k = 0; k < 9; k++) { rowsM[k] = 0; colsM[k] = 0; tripM[k] = 0; }
    posN = 0;

    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            if (board[r][c] != '.') {
                int bit = 1 << (board[r][c] - '1');
                rowsM[r] |= bit;
                colsM[c] |= bit;
                tripM[(r / 3) * 3 + (c / 3)] |= bit;
            } else {
                posR[posN] = r; posC[posN] = c; posN++;
            }
        }
    }

    dfs();
}

// 289. Game of Life
#include "common.h"

// 原地无法直接覆盖旧状态，先用 2 表示「原本是活细胞」，3 表示「原本死、新生」，
// 这样统计邻居时 (board & 1) 仍取到旧状态；最后统一右移一位取新状态。
void gameOfLife(int** board, int boardSize, int* boardColSize) {
    int m = boardSize, n = boardColSize[0];
    int dirs[8][2] = {{-1,0},{1,0},{0,-1},{0,1},{-1,-1},{1,1},{-1,1},{1,-1}};

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int cnt = 0;
            for (int d = 0; d < 8; d++) {
                int x = i + dirs[d][0], y = j + dirs[d][1];
                if (x >= 0 && x < m && y >= 0 && y < n && (board[x][y] & 1))
                    cnt++;
            }
            // 活细胞且 2<=cnt<=3 存活；死细胞且 cnt==3 复活
            if ((board[i][j] & 1) && (cnt == 2 || cnt == 3))
                board[i][j] = 2;  // 1 -> 1
            else if (!(board[i][j] & 1) && cnt == 3)
                board[i][j] = 3;  // 0 -> 1
        }
    }
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            board[i][j] = board[i][j] >> 1;  // 取高位的新状态
}

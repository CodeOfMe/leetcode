// 999. 可用的捕捉 (Available Captures for Rook)
#include "common.h"

// 计算棋盘上车(R)能吃掉的兵(p)数量
int numRookCaptures(char** board, int boardSize) {
    int res = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == 'R') {
                // 向上检查
                for (int x = i - 1; x >= 0; x--) {
                    if (board[x][j] == 'B' || board[x][j] == 'p') {
                        if (board[x][j] == 'p') res++;
                        break;
                    }
                }
                // 向下检查
                for (int x = i + 1; x < 8; x++) {
                    if (board[x][j] == 'B' || board[x][j] == 'p') {
                        if (board[x][j] == 'p') res++;
                        break;
                    }
                }
                // 向左检查
                for (int y = j - 1; y >= 0; y--) {
                    if (board[i][y] == 'B' || board[i][y] == 'p') {
                        if (board[i][y] == 'p') res++;
                        break;
                    }
                }
                // 向右检查
                for (int y = j + 1; y < 8; y++) {
                    if (board[i][y] == 'B' || board[i][y] == 'p') {
                        if (board[i][y] == 'p') res++;
                        break;
                    }
                }
            }
        }
    }
    return res;
}

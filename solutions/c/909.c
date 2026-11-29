// 909. Snakes and Ladders
#include "common.h"

int snakesAndLadders(int** board, int boardSize, int* boardColSize) {
    int n = boardSize;
    int nn = n * n;
    // 构建从下往上蛇形展开的线性表示，arr[sq] 给出该格对应的棋盘值
    int* arr = (int*)malloc(sizeof(int) * (nn + 1));
    arr[0] = 0;
    for (int i = 0; i < n; i++) {
        int r = n - 1 - i;
        for (int j = 0; j < n; j++) {
            int idx = i * n + 1 + j;
            arr[idx] = board[r][(i % 2) ? (n - 1 - j) : j];
        }
    }

    int* q = (int*)malloc(sizeof(int) * nn);
    int* nw = (int*)malloc(sizeof(int) * nn);
    int qn = 1; q[0] = 1;
    char* seen = (char*)calloc(nn + 1, 1);
    int moves = 0;

    while (qn) {
        int w = 0;
        for (int a = 0; a < qn; a++) {
            int sq = q[a];
            if (sq == nn) { free(arr); free(seen); free(q); free(nw); return moves; }
            for (int i = 1; i <= 6; i++) {
                int nx = sq + i;
                if (nx <= nn && !seen[nx]) {
                    seen[nx] = 1;
                    nw[w++] = (arr[nx] == -1) ? nx : arr[nx];
                }
            }
        }
        int* tmp = q; q = nw; nw = tmp;
        qn = w; moves++;
    }

    free(arr); free(seen); free(q); free(nw);
    return -1;
}

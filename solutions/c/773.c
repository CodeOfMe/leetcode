// 773. Sliding Puzzle
#include "common.h"

// BFS 逐层扩展状态（2x3 棋盘展平成 6 字符串），到达 "123450" 返回层数
// 每个位置的相邻位置（展平索引）
static const int adj[6][3] = {{1,3,-1},{0,2,4},{1,5,-1},{0,4,-1},{1,3,5},{2,4,-1}};

int slidingPuzzle(int** board, int boardSize, int* boardColSize) {
    char start[7];
    int k = 0;
    for (int r = 0; r < 2; r++)
        for (int c = 0; c < 3; c++) start[k++] = '0' + board[r][c];
    start[6] = '\0';

    // 访问集合用字符串数组线性查找（状态数很小）
    char used[800][7];
    int usedn = 0;

    char q[800][7];
    int qi[800];
    int qn = 0;
    strcpy(q[qn], start);
    // 找 '0' 的位置
    int z = 0;
    while (start[z] != '0') z++;
    qi[qn] = z; qn++;

    int cnt = 0;
    while (qn > 0) {
        char nq[800][7];
        int nqi[800];
        int nqn = 0;
        for (int t = 0; t < qn; t++) {
            char* s = q[t];
            int i = qi[t];
            strcpy(used[usedn++], s);
            if (strcmp(s, "123450") == 0) return cnt;
            for (int m = 0; m < 3 && adj[i][m] != -1; m++) {
                int mv = adj[i][m];
                char new_s[7];
                strcpy(new_s, s);
                char tmp = new_s[i]; new_s[i] = new_s[mv]; new_s[mv] = tmp;
                int seen = 0;
                for (int u = 0; u < usedn; u++)
                    if (strcmp(used[u], new_s) == 0) { seen = 1; break; }
                if (!seen) { strcpy(nq[nqn], new_s); nqi[nqn] = mv; nqn++; }
            }
        }
        cnt++;
        qn = nqn;
        for (int t = 0; t < nqn; t++) { strcpy(q[t], nq[t]); qi[t] = nqi[t]; }
    }
    return -1;
}

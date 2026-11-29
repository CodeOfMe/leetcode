// 547. Number of Provinces
#include "common.h"

// 忠实移植 Python：用矩阵对角线 m[i][i] 当作"是否已访问"标记，深度优先探索朋友圈。
static int** g_m;
static int g_n;

static void explore(int i) {
    g_m[i][i] = 0;                 // 标记当前节点已访问
    for (int j = 0; j < g_n; j++) {
        if (i != j && g_m[i][j] == g_m[j][j] && g_m[j][j] == 1) {
            explore(j);
        }
    }
}

int findCircleNum(int** isConnected, int isConnectedSize, int* isConnectedColSize) {
    (void)isConnectedColSize;
    g_m = isConnected;
    g_n = isConnectedSize;
    int res = 0;
    for (int i = 0; i < g_n; i++) {
        if (g_m[i][i] == 1) {
            explore(i);
            res++;
        }
    }
    return res;
}

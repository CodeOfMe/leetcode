// 1042. Flower Planting With No Adjacent
#include "common.h"

// 邻接表 + 贪心：每个花园选 1..4 中尚未被相邻花园占用的颜色（取最小者即可）。
int* gardenNoAdj(int N, int** paths, int pathsSize, int* pathsColSize, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * N);
    for (int i = 0; i < N; i++) res[i] = 0;

    // 构建邻接表（每个花园最多存邻接邻居，容量按总边数上界动态分配）
    int* deg = (int*)calloc(N, sizeof(int));
    for (int e = 0; e < pathsSize; e++) {
        deg[paths[e][0] - 1]++;
        deg[paths[e][1] - 1]++;
    }
    int** G = (int**)malloc(sizeof(int*) * N);
    for (int i = 0; i < N; i++) G[i] = (int*)malloc(sizeof(int) * (deg[i] + 1));
    int* fill = (int*)calloc(N, sizeof(int));
    for (int e = 0; e < pathsSize; e++) {
        int x = paths[e][0] - 1, y = paths[e][1] - 1;
        G[x][fill[x]++] = y;
        G[y][fill[y]++] = x;
    }

    for (int i = 0; i < N; i++) {
        bool used[5] = {false, false, false, false, false};
        for (int t = 0; t < deg[i]; t++) {
            int c = res[G[i][t]];
            if (c >= 1 && c <= 4) used[c] = true;
        }
        int col = 1;
        while (used[col]) col++;
        res[i] = col;
    }

    for (int i = 0; i < N; i++) free(G[i]);
    free(G); free(deg); free(fill);
    *returnSize = N;
    return res;
}

// 797. All Paths From Source to Target
#include "common.h"

// DFS：从 0 出发，到达 n-1 时记录当前路径。
static void dfs(int** graph, int* graphColSize, int i, int target,
                int* path, int plen,
                int*** res, int* resSize, int* resCap, int** resCols) {
    path[plen++] = i;
    if (i == target) {
        if (*resSize == *resCap) {
            *resCap = *resCap ? *resCap * 2 : 16;
            *res = (int**)realloc(*res, sizeof(int*) * (*resCap));
            *resCols = (int*)realloc(*resCols, sizeof(int) * (*resCap));
        }
        int* copy = (int*)malloc(sizeof(int) * plen);
        memcpy(copy, path, sizeof(int) * plen);
        (*res)[*resSize] = copy;
        (*resCols)[*resSize] = plen;
        (*resSize)++;
    }
    for (int t = 0; t < graphColSize[i]; t++) {
        dfs(graph, graphColSize, graph[i][t], target, path, plen, res, resSize, resCap, resCols);
    }
}

int** allPathsSourceTarget(int** graph, int graphSize, int* graphColSize,
                           int* returnSize, int** returnColumnSizes) {
    int*** res = (int***)malloc(sizeof(int**));
    *res = NULL;
    int* resCols = NULL;
    int resSize = 0, resCap = 0;
    int* path = (int*)malloc(sizeof(int) * graphSize);
    dfs(graph, graphColSize, 0, graphSize - 1, path, 0, res, &resSize, &resCap, &resCols);
    free(path);
    *returnSize = resSize;
    *returnColumnSizes = resCols;
    int** out = *res;
    free(res);
    return out;
}

// 684. Redundant Connection
#include "common.h"

static int parentArr[1001];

// 查找根节点，带路径压缩
static int findRoot(int x) {
    if (parentArr[x] == 0) return x;
    parentArr[x] = findRoot(parentArr[x]);
    return parentArr[x];
}

int* findRedundantConnection(int** edges, int edgesSize, int* edgesColSize, int* returnSize) {
    for (int i = 0; i <= edgesSize; i++) parentArr[i] = 0;
    int* res = (int*)malloc(sizeof(int) * 2);
    res[0] = 0; res[1] = 0;
    for (int i = 0; i < edgesSize; i++) {
        int x = edges[i][0], y = edges[i][1];
        int rx = findRoot(x - 1), ry = findRoot(y - 1);
        if (rx != ry) {
            parentArr[rx] = ry;   // 合并两个集合
        } else {
            res[0] = x; res[1] = y;   // 合并失败，存在冗余连接
        }
    }
    *returnSize = 2;
    return res;
}

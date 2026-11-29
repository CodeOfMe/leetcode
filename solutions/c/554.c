// 554. Brick Wall
#include "common.h"

// 统计每行砖块边界点（不含墙末尾）出现次数，穿过边界最多的竖线即最少穿砖数
// 结果 = 墙高 m - 最大边界点数
static int cmpInt(const void* a, const void* b) {
    return (*(const int*)a) - (*(const int*)b);
}

int leastBricks(int** wall, int wallSize, int* wallColSize) {
    // 收集所有内部边界点到一个数组，再排序统计频次（避免哈希表）
    int cap = 0;
    for (int i = 0; i < wallSize; i++) cap += wallColSize[i] - 1;  // 每行去掉末尾边界
    int* pts = (int*)malloc(sizeof(int) * (cap > 0 ? cap : 1));
    int cnt = 0;
    for (int i = 0; i < wallSize; i++) {
        int x = 0;
        for (int j = 0; j < wallColSize[i] - 1; j++) {
            x += wall[i][j];
            pts[cnt++] = x;
        }
    }
    int mx = 0;
    if (cnt > 0) {
        qsort(pts, cnt, sizeof(int), cmpInt);
        int run = 1;
        mx = 1;
        for (int i = 1; i < cnt; i++) {
            if (pts[i] == pts[i - 1]) {
                run++;
                if (run > mx) mx = run;
            } else {
                run = 1;
            }
        }
    }
    free(pts);
    return wallSize - mx;  // 总高度减去最大边界点数
}

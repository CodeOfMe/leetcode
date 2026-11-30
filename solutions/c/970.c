// 970. Powerful Integers
#include "common.h"

// 枚举 x^i + y^j <= bound 的所有值，去重后返回。
// 用 seen 数组做去重，忠实还原 Python 的集合逻辑（x==1/y==1 时只取幂 0 一次）。
int* powerfulIntegers(int x, int y, int bound, int* returnSize) {
    int* seen = (int*)calloc(bound + 1, sizeof(int));
    int* res = (int*)malloc(sizeof(int) * (bound + 1));
    int rn = 0;
    long long px = 1;
    while (px <= bound) {
        long long py = 1;
        while (px + py <= bound) {
            int v = (int)(px + py);
            if (!seen[v]) { seen[v] = 1; res[rn++] = v; }
            py *= y;
            if (y == 1) break;
        }
        px *= x;
        if (x == 1) break;
    }
    free(seen);
    *returnSize = rn;
    return res;
}

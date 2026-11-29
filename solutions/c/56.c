// 56. Merge Intervals
#include "common.h"

// 按起点排序后线性合并重叠区间
static int cmp_interval(const void* a, const void* b) {
    int* x = *(int**)a;
    int* y = *(int**)b;
    return (x[0] > y[0]) - (x[0] < y[0]);
}

int** merge(int** intervals, int intervalsSize, int* intervalsColSize,
            int* returnSize, int** returnColumnSizes) {
    (void)intervalsColSize;
    if (intervalsSize == 0) {
        *returnSize = 0;
        *returnColumnSizes = (int*)malloc(0);
        return (int**)malloc(0);
    }

    // 按起点排序
    qsort(intervals, intervalsSize, sizeof(int*), cmp_interval);

    int** res = (int**)malloc(sizeof(int*) * intervalsSize);
    int* colSizes = (int*)malloc(sizeof(int) * intervalsSize);
    int sz = 0;

    for (int k = 0; k < intervalsSize; k++) {
        if (sz == 0 || res[sz - 1][1] < intervals[k][0]) {
            // 结果为空或与上一个不重叠
            res[sz] = (int*)malloc(sizeof(int) * 2);
            res[sz][0] = intervals[k][0];
            res[sz][1] = intervals[k][1];
            colSizes[sz] = 2;
            sz++;
        } else {
            // 重叠，与上一个合并
            int e = intervals[k][1];
            if (e > res[sz - 1][1]) res[sz - 1][1] = e;
        }
    }

    *returnSize = sz;
    *returnColumnSizes = colSizes;
    return res;
}

// 57. Insert Interval：插入新区间后复用 merge 逻辑
int** insert(int** intervals, int intervalsSize, int* intervalsColSize,
             int* newInterval, int newIntervalSize,
             int* returnSize, int** returnColumnSizes) {
    (void)newIntervalSize;
    int n = intervalsSize + 1;
    int** all = (int**)malloc(sizeof(int*) * n);
    for (int k = 0; k < intervalsSize; k++) {
        all[k] = (int*)malloc(sizeof(int) * 2);
        all[k][0] = intervals[k][0];
        all[k][1] = intervals[k][1];
    }
    all[intervalsSize] = (int*)malloc(sizeof(int) * 2);
    all[intervalsSize][0] = newInterval[0];
    all[intervalsSize][1] = newInterval[1];

    int** out = merge(all, n, intervalsColSize, returnSize, returnColumnSizes);
    for (int k = 0; k < n; k++) free(all[k]);
    free(all);
    return out;
}

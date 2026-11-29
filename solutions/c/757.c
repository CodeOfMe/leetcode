// 757. Set Intersection Size At Least Two
#include "common.h"

// 按区间结束位置升序排序，贪心维护已选整数集合 solution（升序）。
// 对每个区间：若已选数不够两个落在区间内，就补选区间末尾的 end-1、end。
static int cmp_end(const void* a, const void* b) {
    int* x = *(int**)a; int* y = *(int**)b;
    if (x[1] != y[1]) return x[1] - y[1];
    return x[0] - y[0];
}

int intersectionSizeTwo(int** intervals, int intervalsSize, int* intervalsColSize) {
    (void)intervalsColSize;
    qsort(intervals, intervalsSize, sizeof(int*), cmp_end);

    // 结果集（升序），最多 2*intervalsSize 个元素
    int* solution = (int*)malloc(sizeof(int) * 2 * intervalsSize);
    int len = 0;

    for (int idx = 0; idx < intervalsSize; idx++) {
        int start = intervals[idx][0], end = intervals[idx][1];
        if (len == 0 || solution[len - 1] < start) {
            // 区间内一个已选数都没有：补两个
            solution[len++] = end - 1;
            solution[len++] = end;
        } else if (solution[len - 2] < start) {
            // 只有一个已选数落在区间内：再补一个
            solution[len++] = end;
        }
        // 否则已有 >=2 个落在区间内，无需补
    }
    int ans = len;
    free(solution);
    return ans;
}

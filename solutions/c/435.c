// 435. Non-overlapping Intervals
#include "common.h"

// 按区间结束时间升序排序
static int cmp_end(const void* a, const void* b) {
    int* x = *(int**)a;
    int* y = *(int**)b;
    return (x[1] > y[1]) - (x[1] < y[1]);
}

// 优化：按结束时间排序后贪心，遇到重叠就移除，否则更新当前终点
int eraseOverlapIntervals(int** intervals, int intervalsSize, int* intervalsColSize) {
    (void)intervalsColSize;
    if (intervalsSize == 0) return 0;
    qsort(intervals, intervalsSize, sizeof(int*), cmp_end);

    int res = 0;
    long long curr = -2147483648LL - 1; // 负无穷，确保第一个区间被选中
    for (int i = 0; i < intervalsSize; i++) {
        if (curr > intervals[i][0]) {
            res++;        // 与上一个选中区间重叠，需移除
        } else {
            curr = intervals[i][1]; // 更新当前终点
        }
    }
    return res;
}

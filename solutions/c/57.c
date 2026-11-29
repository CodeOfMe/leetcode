// 57. Insert Interval
#include "common.h"

// 将新区间插入已排序且不相交的区间列表，并合并重叠区间
int** insert(int** intervals, int intervalsSize, int* intervalsColSize,
             int* newInterval, int newIntervalSize,
             int* returnSize, int** returnColumnSizes) {
    int** new = (int**)malloc(sizeof(int*) * (intervalsSize + 1));
    int cnt = 0;
    int nl = newInterval[0], nr = newInterval[1];
    int i;
    for (i = 0; i < intervalsSize; i++) {
        int* it = intervals[i];
        if (nr < it[0]) {
            break;            // 新区间在当前区间左侧，停止合并
        } else if (it[1] < nl) {
            new[cnt++] = it;  // 当前区间完全在新区间左侧，直接加入结果
        } else {
            nl = it[0] < nl ? it[0] : nl;
            nr = it[1] > nr ? it[1] : nr;
        }
    }
    int* merged = (int*)malloc(sizeof(int) * 2);
    merged[0] = nl; merged[1] = nr;
    new[cnt++] = merged;
    for (; i < intervalsSize; i++) {
        new[cnt++] = intervals[i];
    }
    *returnSize = cnt;
    *returnColumnSizes = (int*)malloc(sizeof(int) * cnt);
    for (int k = 0; k < cnt; k++) (*returnColumnSizes)[k] = 2;
    return new;
}

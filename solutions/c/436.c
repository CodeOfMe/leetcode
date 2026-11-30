// 436. Find Right Interval
#include "common.h"

// 在按起点排序的数组的 [l, r] 范围内二分查找第一个起点 >= x 的位置，返回原索引，否则 -1
static int binarySearch(int** sorted, int* orig, int l, int r, int x) {
    int found = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (sorted[mid][0] >= x) {
            r = mid - 1;
            found = mid;
        } else {
            l = mid + 1;
        }
    }
    return found == -1 ? -1 : orig[found];
}

// 复制并按起点排序，再对每个区间二分查找其右区间
int* findRightInterval(int** intervals, int intervalsSize, int* intervalsColSize, int* returnSize) {
    (void)intervalsColSize;
    int* res = (int*)malloc(sizeof(int) * intervalsSize);
    *returnSize = intervalsSize;
    if (intervalsSize == 0) return res;

    // idx[i] 指向第 i 个原区间；orig[i] 记录其原索引
    int** idx = (int**)malloc(sizeof(int*) * intervalsSize);
    int* orig = (int*)malloc(sizeof(int) * intervalsSize);
    for (int i = 0; i < intervalsSize; i++) { idx[i] = intervals[i]; orig[i] = i; }

    // 按起点排序（同步维护 orig）
    // 简单选择：记录 start 与 orig 一起排序
    for (int i = 0; i < intervalsSize; i++) {
        int best = i;
        for (int j = i + 1; j < intervalsSize; j++)
            if (idx[j][0] < idx[best][0]) best = j;
        if (best != i) {
            int* t = idx[i]; idx[i] = idx[best]; idx[best] = t;
            int oi = orig[i]; orig[i] = orig[best]; orig[best] = oi;
        }
    }

    for (int i = 0; i < intervalsSize; i++) {
        int x = idx[i][1]; // 当前区间终点
        int pos = binarySearch(idx, orig, i + 1, intervalsSize - 1, x);
        res[orig[i]] = pos;
    }
    free(idx);
    free(orig);
    return res;
}

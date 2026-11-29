// 275. H-Index II
#include "common.h"

// 已排序数组，二分查找最大 h 指数
int hIndex(int* citations, int citationsSize) {
    int l = 0, r = citationsSize - 1, res = 0;
    while (l <= r) {
        int mid = (l + r) / 2;
        // 检查 mid 位置是否满足 h 指数条件
        if (citationsSize - mid <= citations[mid]) {
            res = citationsSize - mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return res;
}

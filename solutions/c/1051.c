// 1051. Height Checker
#include "common.h"

// 计数排序：heights 值范围有限（1..100），统计频次再顺序回填，
// 与原数组逐个比较，统计不匹配的位置数。
int heightChecker(int* heights, int heightsSize) {
    int maxh = 0;
    for (int i = 0; i < heightsSize; i++) if (heights[i] > maxh) maxh = heights[i];
    int* cnt = (int*)calloc(maxh + 1, sizeof(int));
    for (int i = 0; i < heightsSize; i++) cnt[heights[i]]++;

    int res = 0;
    int v = 0;
    for (int i = 0; i < heightsSize; i++) {
        while (cnt[v] == 0) v++; // 取排序后的下一个值
        cnt[v]--;
        if (heights[i] != v) res++;
    }
    free(cnt);
    return res;
}

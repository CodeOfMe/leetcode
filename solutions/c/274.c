// 274. H-Index
#include "common.h"

// 升序排序后从左往右找第一个满足 len-i <= citations[i] 的位置
int hIndex(int* citations, int citationsSize) {
    // 升序排序（qsort）
    for (int i = 1; i < citationsSize; i++) {  // 小规模插入排序即可，避免引入比较函数静态符号
        int v = citations[i], j = i - 1;
        while (j >= 0 && citations[j] > v) { citations[j + 1] = citations[j]; j--; }
        citations[j + 1] = v;
    }
    for (int i = 0; i < citationsSize; i++)
        if (citationsSize - i <= citations[i])
            return citationsSize - i;
    return 0;
}

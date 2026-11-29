// 1207. Unique Number of Occurrences
#include "common.h"

static int cmp_int(const void* x, const void* y) {
    return (*(const int*)x) - (*(const int*)y);
}

// 统计每个数字出现次数，再检查这些次数是否唯一
bool uniqueOccurrences(int* arr, int arrSize) {
    // 排序后线性统计频率
    qsort(arr, arrSize, sizeof(int), cmp_int);
    int* freqs = (int*)malloc(sizeof(int) * arrSize);
    int fc = 0;
    int i = 0;
    while (i < arrSize) {
        int j = i;
        while (j < arrSize && arr[j] == arr[i]) j++;
        freqs[fc++] = j - i;
        i = j;
    }
    // 检查频率是否唯一
    qsort(freqs, fc, sizeof(int), cmp_int);
    bool ok = true;
    for (int k = 1; k < fc; k++)
        if (freqs[k] == freqs[k - 1]) { ok = false; break; }
    free(freqs);
    return ok;
}

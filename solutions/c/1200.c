// 1200. Minimum Absolute Difference
#include "common.h"

static int cmp_int(const void* x, const void* y) {
    return (*(const int*)x) - (*(const int*)y);
}

// 排序后求相邻元素最小绝对差，返回所有达到该差值的相邻对
int** minimumAbsDifference(int* arr, int arrSize, int* returnSize) {
    qsort(arr, arrSize, sizeof(int), cmp_int);
    int mn = INT_MAX;
    for (int i = 0; i + 1 < arrSize; i++) {
        int d = arr[i + 1] - arr[i];
        if (d < mn) mn = d;
    }
    int** res = (int**)malloc(sizeof(int*) * arrSize);
    int cnt = 0;
    for (int i = 0; i + 1 < arrSize; i++) {
        if (arr[i + 1] - arr[i] == mn) {
            res[cnt] = (int*)malloc(sizeof(int) * 2);
            res[cnt][0] = arr[i];
            res[cnt][1] = arr[i + 1];
            cnt++;
        }
    }
    *returnSize = cnt;
    return res;
}

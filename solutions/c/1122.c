// 1122. Relative Sort Array
#include "common.h"

static int* g_arr2;
static int g_arr2Size;

// key(x) = arr2 中下标，若不在 arr2 则为 arr2Size + x
static int keyOf(int x) {
    for (int i = 0; i < g_arr2Size; i++)
        if (g_arr2[i] == x) return i;
    return g_arr2Size + x;
}

static int cmpRel(const void* a, const void* b) {
    return keyOf(*(const int*)a) - keyOf(*(const int*)b);
}

int* relativeSortArray(int* arr1, int arr1Size, int* arr2, int arr2Size, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * arr1Size);
    *returnSize = arr1Size;
    memcpy(res, arr1, sizeof(int) * arr1Size);
    g_arr2 = arr2; g_arr2Size = arr2Size;
    qsort(res, arr1Size, sizeof(int), cmpRel);
    return res;
}

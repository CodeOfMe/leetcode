// 888. Fair Candy Swap
#include "common.h"

static int cmpInt(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}
static int bsearchInt(const int* arr, int n, int v) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (arr[mid] == v) return 1;
        if (arr[mid] < v) lo = mid + 1; else hi = mid - 1;
    }
    return 0;
}

int* fairCandySwap(int* A, int ASize, int* B, int BSize, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 2;
    int* aSorted = (int*)malloc(sizeof(int) * (ASize > 0 ? ASize : 1));
    long long sumA = 0, sumB = 0;
    for (int i = 0; i < ASize; i++) { aSorted[i] = A[i]; sumA += A[i]; }
    for (int j = 0; j < BSize; j++) sumB += B[j];
    qsort(aSorted, ASize, sizeof(int), cmpInt);
    long long diff = (sumA - sumB) / 2;          // 双方糖果差值的一半
    for (int j = 0; j < BSize; j++) {
        long long cand = (long long)B[j] + diff;  // c + diff 是否在集合 A 中
        if (cand >= INT_MIN && cand <= INT_MAX && bsearchInt(aSorted, ASize, (int)cand)) {
            res[0] = (int)cand; res[1] = B[j]; free(aSorted); return res;
        }
    }
    free(aSorted); *returnSize = 0; return res;
}

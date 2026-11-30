// 976. Largest Perimeter Triangle
#include "common.h"

// 排序后从大到小检查相邻三边是否能构成三角形，返回第一个（最大）周长。
static int cmp_int(const void* a, const void* b) { return *(int*)a - *(int*)b; }

int largestPerimeter(int* A, int ASize) {
    qsort(A, ASize, sizeof(int), cmp_int);
    for (int i = ASize - 1; i >= 2; i--) {
        if (A[i] < A[i - 1] + A[i - 2]) return A[i] + A[i - 1] + A[i - 2];
    }
    return 0;
}

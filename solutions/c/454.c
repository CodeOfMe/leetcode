// 454. 4Sum II
#include "common.h"

// 统计 A+B 所有两数之和的频次（排序数组 + 二分），再查 -(C+D) 的出现次数
static int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

static int lower_bound(int* arr, int n, int target) {
    int lo = 0, hi = n;
    while (lo < hi) { int mid = lo + (hi - lo) / 2; if (arr[mid] < target) lo = mid + 1; else hi = mid; }
    return lo;
}
static int upper_bound(int* arr, int n, int target) {
    int lo = 0, hi = n;
    while (lo < hi) { int mid = lo + (hi - lo) / 2; if (arr[mid] <= target) lo = mid + 1; else hi = mid; }
    return lo;
}

int fourSumCount(int* nums1, int nums1Size, int* nums2, int nums2Size,
                 int* nums3, int nums3Size, int* nums4, int nums4Size) {
    int m = nums1Size * nums2Size;
    int* ab = (int*)malloc(sizeof(int) * (size_t)m);
    int k = 0;
    for (int i = 0; i < nums1Size; i++)
        for (int j = 0; j < nums2Size; j++)
            ab[k++] = nums1[i] + nums2[j];
    qsort(ab, m, sizeof(int), cmp_int);
    long long res = 0;
    for (int c = 0; c < nums3Size; c++)
        for (int d = 0; d < nums4Size; d++) {
            int target = -nums3[c] - nums4[d];
            res += upper_bound(ab, m, target) - lower_bound(ab, m, target);
        }
    free(ab);
    return (int)res;
}

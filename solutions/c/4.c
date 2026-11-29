// 4. Median of Two Sorted Arrays
#include "common.h"

static int cmpint(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size) {
    // 合并两个有序数组，并排序
    int n = nums1Size + nums2Size;
    int* arr = (int*)malloc(sizeof(int) * (n > 0 ? n : 1));
    for (int i = 0; i < nums1Size; i++) arr[i] = nums1[i];
    for (int i = 0; i < nums2Size; i++) arr[nums1Size + i] = nums2[i];
    qsort(arr, n, sizeof(int), cmpint);

    double ans;
    if (n % 2 == 0) {
        // 长度为偶数，中位数是中间两个数的平均值
        ans = (arr[n / 2] + arr[n / 2 - 1]) / 2.0;
    } else {
        // 长度为奇数，中位数是中间的那个数
        ans = arr[n / 2];
    }
    free(arr);
    return ans;
}

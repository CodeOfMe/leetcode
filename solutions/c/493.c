// 493. Reverse Pairs
#include "common.h"

// 忠实还原 Python 的分治：merge(nums) 返回排序后的数组，
// 合并时统计满足 nums[i] > 2*nums[j] (i<j) 的逆序对个数。
// 对每个 r in right，add = len(left) - bisect_left(left, 2*r)，一旦 add 为 0 即 break。
static long long g_res = 0;

// bisect_left: 在升序数组 a[0..len) 中找第一个 >= target 的下标。
static int bisect_left(long long* a, int len, long long target) {
    int lo = 0, hi = len;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (a[mid] < target) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// 返回升序数组（malloc），长度为 n，调用方负责 free。
static long long* merge(long long* nums, int n) {
    if (n <= 1) {
        long long* out = (long long*)malloc(sizeof(long long) * (n > 0 ? n : 1));
        for (int i = 0; i < n; i++) out[i] = nums[i];
        return out;
    }
    int mid = n / 2;
    long long* left = merge(nums, mid);
    long long* right = merge(nums + mid, n - mid);
    int lsz = mid, rsz = n - mid;

    for (int r = 0; r < rsz; r++) {
        long long t = 2 * right[r];
        int add = lsz - bisect_left(left, lsz, t);
        if (!add) break;
        g_res += add;
    }

    // 归并 left + right（两者均已升序）
    long long* out = (long long*)malloc(sizeof(long long) * n);
    int i = 0, j = 0, k = 0;
    while (i < lsz && j < rsz) out[k++] = left[i] <= right[j] ? left[i++] : right[j++];
    while (i < lsz) out[k++] = left[i++];
    while (j < rsz) out[k++] = right[j++];
    free(left); free(right);
    return out;
}

int reversePairs(int* nums, int numsSize) {
    g_res = 0;
    long long* tmp = (long long*)malloc(sizeof(long long) * (numsSize > 0 ? numsSize : 1));
    for (int i = 0; i < numsSize; i++) tmp[i] = nums[i];
    long long* sorted = merge(tmp, numsSize);
    free(sorted); free(tmp);
    return (int)g_res;
}

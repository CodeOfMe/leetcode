// 327. 区间和的个数
#include "common.h"

// 在有序数组 a[0..n) 中找第一个 >= key 的下标（bisect_left）
static int bisect_left_ll(const long long* a, int n, long long key) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1; else hi = mid;
    }
    return lo;
}

// 在有序数组 a[0..n) 中找第一个 > key 的下标（bisect_right）
static int bisect_right_ll(const long long* a, int n, long long key) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] <= key) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int countRangeSum(int* nums, int numsSize, int lower, int upper) {
    // 维护一个有序的前缀和数组 sums，初始含 0
    long long* sums = (long long*)malloc(sizeof(long long) * (numsSize + 1));
    int cnt = 1;
    sums[0] = 0;
    long long sm = 0;
    long long res = 0;

    for (int idx = 0; idx < numsSize; idx++) {
        sm += nums[idx];
        // 统计区间和落在 [lower, upper] 内的子数组个数，用二分查找加速
        res += bisect_right_ll(sums, cnt, sm - (long long)lower)
             - bisect_left_ll(sums, cnt, sm - (long long)upper);

        // 把新的前缀和插入有序数组，保持有序（bisect.insort）
        int pos = bisect_left_ll(sums, cnt, sm);
        memmove(&sums[pos + 1], &sums[pos], sizeof(long long) * (cnt - pos));
        sums[pos] = sm;
        cnt++;
    }
    free(sums);
    return (int)res;
}

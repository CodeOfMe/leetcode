// 719. Find K-th Smallest Pair Distance
#include "common.h"

// 计算差值不超过 value 的对数：对每个 i，用二分找第一个 > array[i]+value 的位置（从 i 起），
// 减去 i+1 得到满足条件的对数。忠实还原 Python 的 bisect_right 思路。
static int countPairsLTE(int* a, int n, int value) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        // bisect_right(a, a[i]+value, lo=i): 在 [i, n) 中第一个 > a[i]+value 的下标
        int target = a[i] + value;
        int lo = i, hi = n;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (a[mid] <= target) lo = mid + 1;
            else hi = mid;
        }
        total += lo - i - 1;
    }
    return total;
}

static int cmp_int(const void* x, const void* y) {
    int a = *(const int*)x, b = *(const int*)y;
    return (a > b) - (a < b);
}

int smallestDistancePair(int* nums, int numsSize, int k) {
    // 排序，方便二分查找
    qsort(nums, numsSize, sizeof(int), cmp_int);

    // low 取相邻元素最小差值，high 取整个数组最大差值
    int low = INT_MAX;
    for (int i = 0; i + 1 < numsSize; i++) {
        int d = nums[i + 1] - nums[i];
        if (d < low) low = d;
    }
    int high = nums[numsSize - 1] - nums[0];

    // 二分查找：找最小的 mid 使差值不超过 mid 的对数 >= k
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (countPairsLTE(nums, numsSize, mid) < k) low = mid + 1;
        else high = mid;
    }
    return low;
}

// 658. Find K Closest Elements
#include "common.h"

// 复刻 bisect_left：返回第一个 >= x 的下标
static int bisect_left(int* arr, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

// 找到插入位置后向两侧扩展，比较与 x 的距离选出 k 个最近元素
int* findClosestElements(int* arr, int arrSize, int k, int x, int* returnSize) {
    int ind = bisect_left(arr, arrSize, x), n = arrSize;

    if (ind > 0 && ind < n && x - arr[ind - 1] < arr[ind] - x) ind--;

    int l = ind, r = ind + 1;
    for (int t = 0; t < k - 1; t++) {
        if (r >= n || (l > 0 && x - arr[l - 1] <= arr[r] - x)) l--;
        else r++;
    }

    int* res = (int*)malloc(sizeof(int) * k);
    for (int i = 0; i < k; i++) res[i] = arr[l + i];
    *returnSize = k;
    return res;
}

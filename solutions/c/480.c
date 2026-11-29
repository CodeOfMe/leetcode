// 480. Sliding Window Median
#include "common.h"

// 维护一个有序窗口数组：先排序初始窗口，每次移除最左元素 a 并插入新元素 b，
// 中位数取 window[k/2] 与 window[k-k/2-1] 的平均值（对应 Python 的 window[~(k//2)]）
static int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

double* medianSlidingWindow(int* nums, int numsSize, int k, int* returnSize) {
    int* window = (int*)malloc(sizeof(int) * (k > 0 ? k : 1));
    for (int i = 0; i < k; i++) window[i] = nums[i];
    qsort(window, k, sizeof(int), cmp_int);

    int outn = numsSize - k + 1;
    double* medians = (double*)malloc(sizeof(double) * (outn > 0 ? outn : 1));
    int rc = 0;
    for (int idx = 0; idx + k - 1 < numsSize; idx++) {
        int a = nums[idx];
        int b = nums[idx + k - 1];
        int mid1 = k / 2;
        int mid2 = k - k / 2 - 1;
        medians[rc++] = ((double)window[mid1] + (double)window[mid2]) / 2.0;
        // 移除最左元素 a（remove 删除第一个匹配）
        for (int j = 0; j < k; j++) {
            if (window[j] == a) {
                for (int t = j; t < k - 1; t++) window[t] = window[t + 1];
                break;
            }
        }
        // 插入 b 并保持有序（bisect.insort）
        int pos = 0;
        while (pos < k - 1 && window[pos] < b) pos++;
        for (int t = k - 1; t > pos; t--) window[t] = window[t - 1];
        window[pos] = b;
    }
    free(window);
    *returnSize = rc;
    return medians;
}

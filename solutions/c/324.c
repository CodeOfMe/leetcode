// 324. 摆动排序 II
#include "common.h"

// 用大顶堆：先把所有元素放入大顶堆，然后交替填充奇数索引和偶数索引
static void sift_down_max(int* h, int n, int i) {
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, largest = i;
        if (l < n && h[l] > h[largest]) largest = l;
        if (r < n && h[r] > h[largest]) largest = r;
        if (largest == i) break;
        int t = h[i]; h[i] = h[largest]; h[largest] = t;
        i = largest;
    }
}

void wiggleSort(int* nums, int numsSize) {
    // 构建大顶堆
    int* heap = (int*)malloc(sizeof(int) * numsSize);
    for (int i = 0; i < numsSize; i++) heap[i] = nums[i];
    for (int i = numsSize / 2 - 1; i >= 0; i--) sift_down_max(heap, numsSize, i);
    int sz = numsSize;

    // 取堆顶弹出最大值的辅助宏逻辑：用内联循环实现
    // 交替填充奇数索引位置（1, 3, 5...），每次弹出当前最大值
    for (int i = 1; i < numsSize; i += 2) {
        nums[i] = heap[0];
        heap[0] = heap[sz - 1];
        sz--;
        sift_down_max(heap, sz, 0);
    }
    // 交替填充偶数索引位置（0, 2, 4...），每次弹出当前最大值
    for (int i = 0; i < numsSize; i += 2) {
        nums[i] = heap[0];
        heap[0] = heap[sz - 1];
        sz--;
        sift_down_max(heap, sz, 0);
    }
    free(heap);
}

// 1005. Largest Sum of Array After K Negations
#include "common.h"

// 最小堆：以数组实现，忠实还原 Python 的 heapq 解法
static void heap_down(int* h, int n, int i) {
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < n && h[l] < h[s]) s = l;
        if (r < n && h[r] < h[s]) s = r;
        if (s == i) break;
        int t = h[s]; h[s] = h[i]; h[i] = t;
        i = s;
    }
}

int largestSumAfterKNegations(int* A, int ASize, int K) {
    // 将数组转换为最小堆，以便高效地获取最负元素
    int* h = (int*)malloc(sizeof(int) * ASize);
    for (int i = 0; i < ASize; i++) h[i] = A[i];
    for (int i = ASize / 2 - 1; i >= 0; i--) heap_down(h, ASize, i);

    // 弹出并处理最负的元素，推入其相反数
    for (int k = 0; k < K; k++) {
        int val = h[0];
        h[0] = -val;
        heap_down(h, ASize, 0);
    }

    int sum = 0;
    for (int i = 0; i < ASize; i++) sum += h[i]; // 返回堆中所有元素之和
    free(h);
    return sum;
}

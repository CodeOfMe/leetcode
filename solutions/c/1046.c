// 1046. Last Stone Weight
#include "common.h"

// 最大堆模拟。用数组实现的简单最大堆。
static void sift(int* h, int n, int i) {
    while (true) {
        int l = 2*i + 1, r = 2*i + 2, m = i;
        if (l < n && h[l] > h[m]) m = l;
        if (r < n && h[r] > h[m]) m = r;
        if (m == i) break;
        int t = h[i]; h[i] = h[m]; h[m] = t;
        i = m;
    }
}
static int heapPop(int* h, int* n) {
    int top = h[0];
    h[0] = h[*n - 1];
    (*n)--;
    sift(h, *n, 0);
    return top;
}
static void heapPush(int* h, int* n, int v) {
    int i = (*n)++;
    h[i] = v;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p] >= h[i]) break;
        int t = h[i]; h[i] = h[p]; h[p] = t;
        i = p;
    }
}

int lastStoneWeight(int* stones, int stonesSize) {
    int* h = (int*)malloc(sizeof(int) * (stonesSize + 1));
    int n = 0;
    for (int i = 0; i < stonesSize; i++) heapPush(h, &n, stones[i]);
    while (n > 1) {
        int a = heapPop(h, &n);
        int b = heapPop(h, &n);
        heapPush(h, &n, a - b);
    }
    int ans = n == 0 ? 0 : h[0];
    free(h);
    return ans;
}

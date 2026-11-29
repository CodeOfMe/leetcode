// 862. Shortest Subarray with Sum at Least K
#include "common.h"

// 最小堆（按 preSum 再按 preIndex 排序），忠实还原 Python 的堆解法
typedef struct { long long ps; long long pi; } Node;

static void heap_push(Node* h, int* sz, Node v) {
    int i = (*sz)++;
    h[i] = v;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p].ps < h[i].ps || (h[p].ps == h[i].ps && h[p].pi <= h[i].pi)) break;
        Node t = h[p]; h[p] = h[i]; h[i] = t;
        i = p;
    }
}

static Node heap_pop(Node* h, int* sz) {
    Node top = h[0];
    h[0] = h[--(*sz)];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < *sz && (h[l].ps < h[s].ps || (h[l].ps == h[s].ps && h[l].pi < h[s].pi))) s = l;
        if (r < *sz && (h[r].ps < h[s].ps || (h[r].ps == h[s].ps && h[r].pi < h[s].pi))) s = r;
        if (s == i) break;
        Node t = h[s]; h[s] = h[i]; h[i] = t;
        i = s;
    }
    return top;
}

// 返回元素和至少为 K 的最短子数组长度，不存在返回 -1
int shortestSubarray(int* A, int ASize, int K) {
    Node* heap = (Node*)malloc(sizeof(Node) * (ASize + 1));
    int sz = 0;
    long long l = 1LL << 60; // 相当于 Python 的 inf
    long long sm = 0;
    Node init; init.ps = 0; init.pi = -1;
    heap_push(heap, &sz, init); // 初始 (0, -1) 处理边界

    for (int i = 0; i < ASize; i++) {
        sm += A[i];                       // 累加前缀和
        long long dif = sm - K;           // 目标差值
        // 堆顶满足条件或长度不再可能更优时弹出并更新最小长度
        while (sz > 0 && (heap[0].ps <= dif || (long long)i - heap[0].pi >= l)) {
            Node top = heap_pop(heap, &sz);
            if ((long long)i - top.pi < l) l = (long long)i - top.pi;
        }
        Node cur; cur.ps = sm; cur.pi = i;
        heap_push(heap, &sz, cur);        // 当前前缀和入堆
    }
    free(heap);
    return l == (1LL << 60) ? -1 : (int)l;
}

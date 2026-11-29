// 786. Kth Smallest Prime Fraction
#include "common.h"

// 最小堆元素：分数值与 (分子下标 l, 分母下标 r)
typedef struct { double val; int l, r; } Node;

static void heap_push(Node* h, int* sz, Node x) {
    int i = (*sz)++;
    h[i] = x;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p].val <= h[i].val) break;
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
        if (l < *sz && h[l].val < h[s].val) s = l;
        if (r < *sz && h[r].val < h[s].val) s = r;
        if (s == i) break;
        Node t = h[s]; h[s] = h[i]; h[i] = t;
        i = s;
    }
    return top;
}

// 用最小堆枚举分数，返回第 K 小的质分数 [分子, 分母]
int* kthSmallestPrimeFraction(int* A, int ASize, int K, int* returnSize) {
    int n = ASize;
    // used[l*n+r] 标记分数对是否已入堆，避免重复
    bool* used = (bool*)calloc((size_t)n * n, 1);
    Node* heap = (Node*)malloc(sizeof(Node) * (2 * K + 4));
    int sz = 0;

    heap_push(heap, &sz, (Node){ (double)A[0] / A[n - 1], 0, n - 1 });
    used[0 * n + (n - 1)] = true;

    int l = 0, r = n - 1;
    for (int i = 0; i < K; i++) {
        if (sz == 0) break;                 // 堆空则结束
        Node cur = heap_pop(heap, &sz);
        l = cur.l; r = cur.r;

        // 左侧下一个分数组合 (l+1, r)
        if (l + 1 < r && !used[(l + 1) * n + r]) {
            heap_push(heap, &sz, (Node){ (double)A[l + 1] / A[r], l + 1, r });
            used[(l + 1) * n + r] = true;
        }
        // 右侧上一个分数组合 (l, r-1)
        if (l < r - 1 && !used[l * n + (r - 1)]) {
            heap_push(heap, &sz, (Node){ (double)A[l] / A[r - 1], l, r - 1 });
            used[l * n + (r - 1)] = true;
        }
    }
    free(used); free(heap);
    int* res = (int*)malloc(sizeof(int) * 2);
    res[0] = A[l]; res[1] = A[r];
    *returnSize = 2;
    return res;
}

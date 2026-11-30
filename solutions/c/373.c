// 373. Find K Pairs with Smallest Sums
#include "common.h"

// 最小堆存放 (和, i, j)。先把每个 nums1[i] 与 nums2[0] 的组合入堆，
// 每次弹出最小和，再把 (i, j+1) 入堆，直到取满 k 对。
// 堆元素：sum, i, j 三个 int 打包成定长数组维护。
typedef struct { int sum; int i; int j; } HeapNode;

static void heap_swap(HeapNode* a, HeapNode* b) { HeapNode t = *a; *a = *b; *b = t; }

static void heap_push(HeapNode* h, int* sz, HeapNode node) {
    int idx = (*sz)++;
    h[idx] = node;
    while (idx > 0) {
        int p = (idx - 1) / 2;
        if (h[p].sum <= h[idx].sum) break;
        heap_swap(&h[p], &h[idx]);
        idx = p;
    }
}

static HeapNode heap_pop(HeapNode* h, int* sz) {
    HeapNode top = h[0];
    h[0] = h[--(*sz)];
    int idx = 0;
    while (1) {
        int l = 2 * idx + 1, r = 2 * idx + 2, smallest = idx;
        if (l < *sz && h[l].sum < h[smallest].sum) smallest = l;
        if (r < *sz && h[r].sum < h[smallest].sum) smallest = r;
        if (smallest == idx) break;
        heap_swap(&h[idx], &h[smallest]);
        idx = smallest;
    }
    return top;
}

int** kSmallestPairs(int* nums1, int nums1Size, int* nums2, int nums2Size,
                     int k, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    *returnColumnSizes = NULL;
    if (nums1Size == 0 || nums2Size == 0 || k <= 0) return NULL;

    int n = nums2Size;
    int cap = nums1Size < k ? nums1Size : k;
    HeapNode* heap = (HeapNode*)malloc(sizeof(HeapNode) * nums1Size);
    int hsz = 0;
    for (int i = 0; i < nums1Size; i++) {
        HeapNode nd; nd.sum = nums1[i] + nums2[0]; nd.i = i; nd.j = 0;
        heap_push(heap, &hsz, nd);
    }

    int** res = (int**)malloc(sizeof(int*) * k);
    int* cols = (int*)malloc(sizeof(int) * k);
    int cnt = 0;
    while (hsz > 0 && cnt < k) {
        HeapNode top = heap_pop(heap, &hsz);
        cnt++;
        int* pair = (int*)malloc(sizeof(int) * 2);
        pair[0] = nums1[top.i]; pair[1] = nums2[top.j];
        res[cnt - 1] = pair; cols[cnt - 1] = 2;
        if (top.j + 1 < n) {
            HeapNode nd; nd.sum = nums1[top.i] + nums2[top.j + 1]; nd.i = top.i; nd.j = top.j + 1;
            heap_push(heap, &hsz, nd);
        }
    }
    (void)cap;
    free(heap);
    *returnSize = cnt;
    *returnColumnSizes = cols;
    return res;
}

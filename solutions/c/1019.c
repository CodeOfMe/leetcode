// 1019. Next Greater Node In Linked List
#include "common.h"

// 用最小堆（按节点值）找出每个节点的下一个更大值。
// 对应 Python heapq 解法。这里手写小顶堆。
typedef struct { int val; int idx; } Item;

static void heap_push(Item* h, int* size, Item it) {
    int i = (*size)++;
    h[i] = it;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p].val <= h[i].val) break;
        Item t = h[p]; h[p] = h[i]; h[i] = t;
        i = p;
    }
}
static Item heap_pop(Item* h, int* size) {
    Item top = h[0];
    h[0] = h[--(*size)];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < *size && h[l].val < h[s].val) s = l;
        if (r < *size && h[r].val < h[s].val) s = r;
        if (s == i) break;
        Item t = h[s]; h[s] = h[i]; h[i] = t;
        i = s;
    }
    return top;
}

int* nextLargerNodes(struct ListNode* head, int* returnSize) {
    // 统计长度
    int n = 0;
    for (struct ListNode* p = head; p; p = p->next) n++;
    int* res = (int*)malloc(sizeof(int) * (n > 0 ? n : 1));
    for (int i = 0; i < n; i++) res[i] = 0;
    Item* heap = (Item*)malloc(sizeof(Item) * (n > 0 ? n : 1));
    int hsize = 0, j = 0;
    for (struct ListNode* p = head; p; p = p->next, j++) {
        while (hsize > 0 && heap[0].val < p->val) {
            Item top = heap_pop(heap, &hsize);
            res[top.idx] = p->val;
        }
        Item it; it.val = p->val; it.idx = j;
        heap_push(heap, &hsize, it);
    }
    free(heap);
    *returnSize = n;
    return res;
}

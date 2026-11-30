// 332. Reconstruct Itinerary
#include "common.h"

// 用最小堆维护每个出发地的目的地集合，忠实还原 Python 里 heapsort/堆 的贪心思路。
// 这里用排序数组 + 指针模拟最小堆：先对每个起点的目的地排序，再依次取最小。

typedef struct {
    char *dest;
} Edge;

// 起点字符串哈希
static unsigned long strhash(const char *s) {
    unsigned long h = 1469598103934665603UL;
    for (; *s; s++) { h ^= (unsigned char)*s; h *= 1099511628211UL; }
    return h;
}

#define HTSIZE 1024

typedef struct {
    char *src;
    Edge *edges;
    int count;
    int idx;       // 下一个未访问目的地下标
} Bucket;

static Bucket buckets[HTSIZE];

char** findItinerary(char*** tickets, int ticketsSize, int* ticketsColSize, int* returnSize) {
    (void)ticketsColSize;
    for (int i = 0; i < HTSIZE; i++) { buckets[i].src = NULL; buckets[i].edges = NULL; buckets[i].count = 0; buckets[i].idx = 0; }

    // 收集：按起点分组
    for (int i = 0; i < ticketsSize; i++) {
        char *a = tickets[i][0], *b = tickets[i][1];
        unsigned long h = strhash(a) % HTSIZE;
        while (buckets[h].src && strcmp(buckets[h].src, a) != 0) h = (h + 1) % HTSIZE;
        if (!buckets[h].src) {
            buckets[h].src = a;
            buckets[h].edges = (Edge*)malloc(sizeof(Edge) * ticketsSize);
            buckets[h].count = 0; buckets[h].idx = 0;
        }
        buckets[h].edges[buckets[h].count++].dest = b;
    }

    // 对每个起点目的地排序（模拟最小堆）
    for (int i = 0; i < HTSIZE; i++) {
        if (!buckets[i].src) continue;
        for (int p = 1; p < buckets[i].count; p++) {
            Edge key = buckets[i].edges[p];
            int q = p - 1;
            while (q >= 0 && strcmp(buckets[i].edges[q].dest, key.dest) > 0) {
                buckets[i].edges[q + 1] = buckets[i].edges[q]; q--;
            }
            buckets[i].edges[q + 1] = key;
        }
    }

    // 用数组模拟栈
    int cap = ticketsSize + 1;
    char **stack = (char**)malloc(sizeof(char*) * cap);
    char **reached = (char**)malloc(sizeof(char*) * cap);
    int top = 0, rc = 0;
    stack[top++] = "JFK";

    while (top > 0) {
        char *cur = stack[top - 1];
        unsigned long h = strhash(cur) % HTSIZE;
        Bucket *bk = NULL;
        while (buckets[h].src) {
            if (strcmp(buckets[h].src, cur) == 0) { bk = &buckets[h]; break; }
            h = (h + 1) % HTSIZE;
        }
        if (bk && bk->idx < bk->count) {
            stack[top++] = bk->edges[bk->idx++].dest;   // 推入下一个目的地
        } else {
            reached[rc++] = stack[--top];             // 没有邻接点，加入已到达路径
        }
    }

    // 反转路径
    char **res = (char**)malloc(sizeof(char*) * rc);
    for (int i = 0; i < rc; i++) res[i] = reached[rc - 1 - i];
    *returnSize = rc;
    free(stack); free(reached);
    for (int i = 0; i < HTSIZE; i++) free(buckets[i].edges);
    return res;
}

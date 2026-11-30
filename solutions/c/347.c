// 347. Top K Frequent Elements
#include "common.h"

// 忠实还原 Python 里 Counter(nums).most_common(k) 的解法：
// 先用哈希表统计每个元素的频率（保留首次出现顺序），再按频率降序、
// 同频率按首次出现升序排序，取前 k 个。

typedef struct {
    int *keys;
    int *cnts;
    int *first;
    unsigned char *occ;
    int mask;
} HMap;

static HMap hmap_new(int cap) {
    int c = 1;
    while (c < cap) c <<= 1;
    HMap h;
    h.mask = c - 1;
    h.keys = (int *)calloc((size_t)c, sizeof(int));
    h.cnts = (int *)calloc((size_t)c, sizeof(int));
    h.first = (int *)calloc((size_t)c, sizeof(int));
    h.occ = (unsigned char *)calloc((size_t)c, 1);
    return h;
}

static void hmap_free(HMap *h) {
    free(h->keys); free(h->cnts); free(h->first); free(h->occ);
}

static unsigned long long hmix(int x) {
    unsigned long long z = (unsigned long long)(unsigned int)x;
    z ^= z >> 33; z *= 0xff51afd7ed558ccdULL;
    z ^= z >> 33; z *= 0xc4ceb9fe1a85ec53ULL;
    z ^= z >> 33; return z;
}

// 给键 k 计数 +1；不存在则插入并记录首次出现下标 idx
static void hmap_add(HMap *h, int k, int idx) {
    int p = (int)(hmix(k) & (unsigned long long)h->mask);
    while (h->occ[p]) {
        if (h->keys[p] == k) { h->cnts[p]++; return; }
        p = (p + 1) & h->mask;
    }
    h->occ[p] = 1; h->keys[p] = k; h->cnts[p] = 1; h->first[p] = idx;
}

typedef struct { int key, cnt, first; } Entry;

static int cmp_entry(const void *a, const void *b) {
    const Entry *x = (const Entry *)a, *y = (const Entry *)b;
    if (x->cnt != y->cnt) return y->cnt - x->cnt; // 频率降序
    return x->first - y->first;                   // 同频率按首次出现升序
}

int* topKFrequent(int* nums, int numsSize, int k, int* returnSize) {
    HMap h = hmap_new(numsSize * 2 + 16);
    for (int i = 0; i < numsSize; i++) hmap_add(&h, nums[i], i);

    Entry *ents = (Entry *)malloc(sizeof(Entry) * (size_t)numsSize);
    int n = 0;
    for (int p = 0; p <= h.mask; p++) {
        if (h.occ[p]) { ents[n].key = h.keys[p]; ents[n].cnt = h.cnts[p]; ents[n].first = h.first[p]; n++; }
    }
    qsort(ents, (size_t)n, sizeof(Entry), cmp_entry);

    int *res = (int *)malloc(sizeof(int) * (size_t)k);
    int take = k < n ? k : n;
    for (int i = 0; i < take; i++) res[i] = ents[i].key;
    *returnSize = take;

    free(ents);
    hmap_free(&h);
    return res;
}

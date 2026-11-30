// 349. Intersection of Two Arrays
#include "common.h"

// 忠实还原 Python 里 list(set(nums1) & set(nums2))：
// 用开放寻址线性探测哈希集合去重 nums1，再遍历 nums2 收集交集（每个值只取一次）。

typedef struct {
    int *keys;
    unsigned char *occ;
    int mask;
} HSet;

static HSet hset_new(int cap) {
    int c = 1;
    while (c < cap) c <<= 1;
    HSet h;
    h.mask = c - 1;
    h.keys = (int *)calloc((size_t)c, sizeof(int));
    h.occ = (unsigned char *)calloc((size_t)c, 1);
    return h;
}

static void hset_free(HSet *h) {
    free(h->keys); free(h->occ);
}

static unsigned long long hmix(int x) {
    unsigned long long z = (unsigned long long)(unsigned int)x;
    z ^= z >> 33; z *= 0xff51afd7ed558ccdULL;
    z ^= z >> 33; z *= 0xc4ceb9fe1a85ec53ULL;
    z ^= z >> 33; return z;
}

static void hset_put(HSet *h, int k) {
    int p = (int)(hmix(k) & (unsigned long long)h->mask);
    while (h->occ[p]) {
        if (h->keys[p] == k) return;
        p = (p + 1) & h->mask;
    }
    h->occ[p] = 1; h->keys[p] = k;
}

static int hset_has(HSet *h, int k) {
    int p = (int)(hmix(k) & (unsigned long long)h->mask);
    while (h->occ[p]) {
        if (h->keys[p] == k) return 1;
        p = (p + 1) & h->mask;
    }
    return 0;
}

int* intersection(int* nums1, int nums1Size, int* nums2, int nums2Size, int* returnSize) {
    HSet s1 = hset_new(nums1Size * 2 + 16);
    for (int i = 0; i < nums1Size; i++) hset_put(&s1, nums1[i]);

    // res 收集交集；seen 保证每个交集值只出现一次（模拟集合去重）
    HSet seen = hset_new(nums2Size * 2 + 16);
    int *res = (int *)malloc(sizeof(int) * (size_t)(nums2Size > nums1Size ? nums2Size : nums1Size));
    int n = 0;
    for (int i = 0; i < nums2Size; i++) {
        if (hset_has(&s1, nums2[i]) && !hset_has(&seen, nums2[i])) {
            hset_put(&seen, nums2[i]);
            res[n++] = nums2[i];
        }
    }
    *returnSize = n;
    hset_free(&s1); hset_free(&seen);
    return res;
}

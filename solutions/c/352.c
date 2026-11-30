// 352. Data Stream as Disjoint Intervals
#include "common.h"

// 忠实还原 Python 版：维护 starts/ends 两个有序数组（首尾各放一个哨兵，
// 模拟 -inf/+inf），以及 used 集合去重。addNum 用二分定位插入位置并按相邻关系合并。

// 哨兵取值远离 val 范围 [0, 1e7]，且 +1 不会溢出 int。
#define LO_SENT (-1000000000)
#define HI_SENT (1000000000)

typedef struct {
    int *keys;
    unsigned char *occ;
    int mask;
} HSet;

static HSet hset_new(int cap) {
    int c = 16;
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

static int hset_has(HSet *h, int k) {
    int p = (int)(hmix(k) & (unsigned long long)h->mask);
    while (h->occ[p]) {
        if (h->keys[p] == k) return 1;
        p = (p + 1) & h->mask;
    }
    return 0;
}

static void hset_put(HSet *h, int k) {
    int p = (int)(hmix(k) & (unsigned long long)h->mask);
    while (h->occ[p]) {
        if (h->keys[p] == k) return;
        p = (p + 1) & h->mask;
    }
    h->occ[p] = 1; h->keys[p] = k;
}

// 哈希集合扩容（线性探测不能装太满）
static void hset_grow(HSet *h) {
    int oldcap = h->mask + 1;
    HSet nh = hset_new(oldcap * 4);
    for (int i = 0; i < oldcap; i++) {
        if (h->occ[i]) hset_put(&nh, h->keys[i]);
    }
    hset_free(h);
    *h = nh;
}

typedef struct {
    int *starts;
    int *ends;
    int len;       // 含首尾哨兵
    int cap;
    HSet used;
} SummaryRanges;

// bisect_left：在 [0,len) 找第一个 >= val 的下标
static int bisect_left(const int *a, int len, int val) {
    int lo = 0, hi = len;
    while (lo < hi) {
        int m = lo + (hi - lo) / 2;
        if (a[m] < val) lo = m + 1; else hi = m;
    }
    return lo;
}

SummaryRanges* summaryRangesCreate(void) {
    SummaryRanges* obj = (SummaryRanges*)malloc(sizeof(SummaryRanges));
    obj->cap = 16;
    obj->starts = (int*)malloc(sizeof(int) * (size_t)obj->cap);
    obj->ends = (int*)malloc(sizeof(int) * (size_t)obj->cap);
    obj->starts[0] = LO_SENT; obj->ends[0] = LO_SENT;
    obj->starts[1] = HI_SENT; obj->ends[1] = HI_SENT;
    obj->len = 2;
    obj->used = hset_new(16);
    return obj;
}

void summaryRangesAddNum(SummaryRanges* obj, int val) {
    if (hset_has(&obj->used, val)) return; // val not in used
    hset_put(&obj->used, val);
    if (obj->used.mask + 1 <= (obj->len) * 2) hset_grow(&obj->used);

    int i = bisect_left(obj->starts, obj->len, val) - 1;
    if (obj->ends[i] + 1 == val && val + 1 == obj->starts[i + 1]) {
        // val 正好填补两个区间之间的间隙，合并这两个区间
        for (int j = i + 1; j + 1 < obj->len; j++) {
            obj->starts[j] = obj->starts[j + 1];
            obj->ends[j] = obj->ends[j + 1];
        }
        obj->ends[i] = obj->ends[i + 1];
        obj->len--;
    } else if (obj->ends[i] + 1 == val) {
        obj->ends[i] += 1; // 紧邻当前区间结束点
    } else if (obj->starts[i + 1] == val + 1) {
        obj->starts[i + 1] -= 1; // 紧邻下一个区间起始点
    } else if (val > obj->ends[i]) {
        // 独立新区间，插入到 i+1
        if (obj->len + 1 > obj->cap) {
            obj->cap *= 2;
            obj->starts = (int*)realloc(obj->starts, sizeof(int) * (size_t)obj->cap);
            obj->ends = (int*)realloc(obj->ends, sizeof(int) * (size_t)obj->cap);
        }
        for (int j = obj->len; j > i + 1; j--) {
            obj->starts[j] = obj->starts[j - 1];
            obj->ends[j] = obj->ends[j - 1];
        }
        obj->starts[i + 1] = val;
        obj->ends[i + 1] = val;
        obj->len++;
    }
}

int** summaryRangesGetIntervals(SummaryRanges* obj, int* returnSize, int** returnColumnSizes) {
    int n = obj->len - 2; // 去掉首尾哨兵
    int** res = (int**)malloc(sizeof(int*) * (size_t)(n > 0 ? n : 1));
    int* cols = (int*)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    for (int i = 0; i < n; i++) {
        res[i] = (int*)malloc(sizeof(int) * 2);
        res[i][0] = obj->starts[i + 1];
        res[i][1] = obj->ends[i + 1];
        cols[i] = 2;
    }
    *returnSize = n;
    *returnColumnSizes = cols;
    return res;
}

void summaryRangesFree(SummaryRanges* obj) {
    free(obj->starts);
    free(obj->ends);
    hset_free(&obj->used);
    free(obj);
}

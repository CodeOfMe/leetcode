// 1001. Grid Illumination
#include "common.h"

// 用开放寻址线性探测哈希表，忠实还原 Python 里哈希集合 + 方向计数器的解法。
// 行/列/两条对角线各用一个 int->int 计数表；灯位置集合用 (r,c) 编码成 long long 键。
typedef struct {
    long long *keys;
    int *vals;
    unsigned char *occ;
    int mask;
} HMap;

static HMap hmap_new(int cap) {
    int c = 1;
    while (c < cap) c <<= 1;
    HMap h;
    h.mask = c - 1;
    h.keys = (long long *)calloc((size_t)c, sizeof(long long));
    h.vals = (int *)calloc((size_t)c, sizeof(int));
    h.occ = (unsigned char *)calloc((size_t)c, 1);
    return h;
}

static void hmap_free(HMap *h) {
    free(h->keys); free(h->vals); free(h->occ);
}

static unsigned long long hmix(long long x) {
    unsigned long long z = (unsigned long long)x;
    z ^= z >> 33; z *= 0xff51afd7ed558ccdULL;
    z ^= z >> 33; z *= 0xc4ceb9fe1a85ec53ULL;
    z ^= z >> 33; return z;
}

// 计数表：给键 k 增加 d（不存在则插入）
static void hmap_add(HMap *h, long long k, int d) {
    int p = (int)(hmix(k) & (unsigned long long)h->mask);
    while (h->occ[p]) {
        if (h->keys[p] == k) { h->vals[p] += d; return; }
        p = (p + 1) & h->mask;
    }
    h->occ[p] = 1; h->keys[p] = k; h->vals[p] = d;
}

static int hmap_get(HMap *h, long long k) {
    int p = (int)(hmix(k) & (unsigned long long)h->mask);
    while (h->occ[p]) {
        if (h->keys[p] == k) return h->vals[p];
        p = (p + 1) & h->mask;
    }
    return 0;
}

// 集合：插入 / 删除 / 查询。删除只把 vals 置 0（保留槽位），避免破坏线性探测链。
static void hset_put(HMap *h, long long k) {
    int p = (int)(hmix(k) & (unsigned long long)h->mask);
    while (h->occ[p]) {
        if (h->keys[p] == k) { h->vals[p] = 1; return; }
        p = (p + 1) & h->mask;
    }
    h->occ[p] = 1; h->keys[p] = k; h->vals[p] = 1;
}

static int hset_has(HMap *h, long long k) {
    int p = (int)(hmix(k) & (unsigned long long)h->mask);
    while (h->occ[p]) {
        if (h->keys[p] == k) return h->vals[p] == 1;
        p = (p + 1) & h->mask;
    }
    return 0;
}

static void hset_del(HMap *h, long long k) {
    int p = (int)(hmix(k) & (unsigned long long)h->mask);
    while (h->occ[p]) {
        if (h->keys[p] == k) { h->vals[p] = 0; return; }
        p = (p + 1) & h->mask;
    }
}

static long long lamp_key(int r, int c) {
    return ((long long)r << 32) | (unsigned int)c;
}

int* gridIllumination(int N, int** lamps, int lampsSize, int* lampsColSize,
                      int** queries, int queriesSize, int* queriesColSize, int* returnSize) {
    (void)lampsColSize; (void)queriesColSize;
    int cap = lampsSize * 4 + 16;
    HMap lampsOn = hmap_new(cap);
    HMap rowsOn = hmap_new(cap);
    HMap colsOn = hmap_new(cap);
    HMap diagTLBR = hmap_new(cap); // 主对角线 c - r
    HMap diagBLTR = hmap_new(cap); // 副对角线 c + r - N

    // 初始化灯的状态集合和方向计数器
    for (int i = 0; i < lampsSize; i++) {
        int r = lamps[i][0], c = lamps[i][1];
        if (hset_has(&lampsOn, lamp_key(r, c))) continue; // 去重，避免重复计数
        hset_put(&lampsOn, lamp_key(r, c));
        hmap_add(&rowsOn, r, 1);
        hmap_add(&colsOn, c, 1);
        hmap_add(&diagTLBR, (long long)c - r, 1);
        hmap_add(&diagBLTR, (long long)c + r - N, 1);
    }

    int *result = (int *)malloc(sizeof(int) * queriesSize);
    *returnSize = 0;

    // 对每个查询位置进行检查
    for (int i = 0; i < queriesSize; i++) {
        int r = queries[i][0], c = queries[i][1];
        if (hmap_get(&rowsOn, r) > 0 || hmap_get(&colsOn, c) > 0 ||
            hmap_get(&diagTLBR, (long long)c - r) > 0 ||
            hmap_get(&diagBLTR, (long long)c + r - N) > 0) {
            result[(*returnSize)++] = 1; // 灯照亮
        } else {
            result[(*returnSize)++] = 0; // 灯未照亮
        }

        // 检查周围（含自身）九宫格内的灯并熄灭、更新状态
        int dr[9] = {0, 0, 0, -1, -1, -1, 1, 1, 1};
        int dc[9] = {0, -1, 1, 0, -1, 1, 0, -1, 1};
        for (int k = 0; k < 9; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            long long key = lamp_key(nr, nc);
            if (hset_has(&lampsOn, key)) {
                hset_del(&lampsOn, key);
                hmap_add(&rowsOn, nr, -1);
                hmap_add(&colsOn, nc, -1);
                hmap_add(&diagTLBR, (long long)nc - nr, -1);
                hmap_add(&diagBLTR, (long long)nc + nr - N, -1);
            }
        }
    }

    hmap_free(&lampsOn); hmap_free(&rowsOn); hmap_free(&colsOn);
    hmap_free(&diagTLBR); hmap_free(&diagBLTR);
    return result;
}

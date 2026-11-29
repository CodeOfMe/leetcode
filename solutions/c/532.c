// 532. K-diff Pairs in an Array
#include "common.h"

// 忠实移植 Python 的字典计数逻辑。用一个开放寻址线性探测哈希表记录每个数字出现的次数。
// 表大小取不小于 4*numsSize 的 2 的幂，保证负载低、线性探测可终止。
typedef struct {
    int* keys;
    int* vals;     // 出现次数
    int* occ;      // 0/1 槽位占用
    int mask;      // size-1
} HMap;

static unsigned long long hsh(int k) {
    long long x = (long long)k + 1000000007LL;
    x = (x ^ (x >> 16)) * 0x9E3779B1LL;
    return (unsigned long long)x;
}

static int has(HMap* h, int k) {
    unsigned long long p = hsh(k) & h->mask;
    while (h->occ[p]) {
        if (h->keys[p] == k) return 1;
        p = (p + 1) & h->mask;
    }
    return 0;
}

static int getv(HMap* h, int k) {
    unsigned long long p = hsh(k) & h->mask;
    while (h->occ[p]) {
        if (h->keys[p] == k) return h->vals[p];
        p = (p + 1) & h->mask;
    }
    return 0;
}

static void setv(HMap* h, int k, int v) {
    unsigned long long p = hsh(k) & h->mask;
    while (h->occ[p]) {
        if (h->keys[p] == k) { h->vals[p] = v; return; }
        p = (p + 1) & h->mask;
    }
    h->occ[p] = 1; h->keys[p] = k; h->vals[p] = v;
}

static int next_pow2(int x) { int p = 1; while (p < x) p <<= 1; return p; }

int findPairs(int* nums, int numsSize, int k) {
    int size = next_pow2(4 * numsSize + 8);
    HMap h;
    h.keys = (int*)calloc(size, sizeof(int));
    h.vals = (int*)calloc(size, sizeof(int));
    h.occ = (int*)calloc(size, sizeof(int));
    h.mask = size - 1;

    int pair = 0;
    for (int i = 0; i < numsSize; i++) {
        int num = nums[i];
        // 防溢出：用 long long 做 num±k 的查询键（k 范围可达 INT_MAX）
        long long mk = (long long)num - k, pk = (long long)num + k;
        int in_minus = ((mk >= INT_MIN && mk <= INT_MAX) && has(&h, (int)mk)) ? 1 : 0;
        int in_plus = ((pk >= INT_MIN && pk <= INT_MAX) && has(&h, (int)pk)) ? 1 : 0;
        int cond = (in_minus || in_plus) &&
                   (!has(&h, num) || (k == 0 && getv(&h, num) == 1)) &&
                   k >= 0;
        if (cond) {
            if (in_minus && k != 0) pair++;
            if (in_plus) pair++;
            if (has(&h, num)) { setv(&h, num, getv(&h, num) + 1); continue; }
        }
        if (!has(&h, num)) setv(&h, num, 1);
    }
    free(h.keys); free(h.vals); free(h.occ);
    return pair;
}

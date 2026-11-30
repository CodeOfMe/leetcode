// 446. Arithmetic Slices II - Subsequence
#include "common.h"

// 简单开放寻址哈希表：键 long long(差值)，值 int(子序列数)。C 无 STL，手写一个。
typedef struct { long long* keys; int* vals; char* used; int cap; int size; } HMap;

static void hinit(HMap* m, int cap) {
    m->keys = (long long*)malloc(sizeof(long long) * cap);
    m->vals = (int*)calloc(cap, sizeof(int));
    m->used = (char*)calloc(cap, 1);
    m->cap = cap; m->size = 0;
}
static void hfree(HMap* m) { free(m->keys); free(m->vals); free(m->used); }
static unsigned long long hmix(long long k) {
    unsigned long long x = (unsigned long long)k;
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ULL; x ^= x >> 33;
    return x;
}
static int hfind(HMap* m, long long k) {
    int i = (int)(hmix(k) & (unsigned long long)(m->cap - 1));
    while (m->used[i]) { if (m->keys[i] == k) return i; i = (i + 1) & (m->cap - 1); }
    return -1;
}
static void hgrow(HMap* m) {
    int oc = m->cap; long long* ok = m->keys; int* ov = m->vals; char* ou = m->used;
    hinit(m, oc * 2);
    for (int j = 0; j < oc; j++) if (ou[j]) {
        int i = (int)(hmix(ok[j]) & (unsigned long long)(m->cap - 1));
        while (m->used[i]) i = (i + 1) & (m->cap - 1);
        m->used[i] = 1; m->keys[i] = ok[j]; m->vals[i] = ov[j]; m->size++;
    }
    free(ok); free(ov); free(ou);
}
static int hget(HMap* m, long long k, int def) {
    int i = hfind(m, k); return i < 0 ? def : m->vals[i];
}
// m[k] += d，键不存在则新建为 d
static void hadd(HMap* m, long long k, int d) {
    if ((m->size + 1) * 10 >= m->cap * 7) hgrow(m);
    int i = (int)(hmix(k) & (unsigned long long)(m->cap - 1));
    while (m->used[i]) { if (m->keys[i] == k) { m->vals[i] += d; return; } i = (i + 1) & (m->cap - 1); }
    m->used[i] = 1; m->keys[i] = k; m->vals[i] = d; m->size++;
}

// 与 Python 一致：
//   dp[j][diff] = dp[j].get(diff,0) + dp[i].get(diff,1)
//   若 diff 在 dp[i] 中：res += dp[i][diff]; dp[j][diff] += 1
// 差值用 long long，避免 A[j]-A[i] 在 int 上溢出。
int numberOfArithmeticSlices(int* A, int ASize) {
    if (ASize == 0) return 0;
    HMap* dp = (HMap*)malloc(sizeof(HMap) * ASize);
    for (int i = 0; i < ASize; i++) hinit(&dp[i], 16);
    long long res = 0;
    for (int j = 0; j < ASize; j++) {
        for (int i = 0; i < j; i++) {
            long long diff = (long long)A[j] - A[i];
            // dp[j][diff] = dp[j].get(diff,0) + dp[i].get(diff,1)
            // dp[j] 当前已含旧值，故只需累加 dp[i].get(diff,1)
            hadd(&dp[j], diff, hget(&dp[i], diff, 1));
            if (hfind(&dp[i], diff) >= 0) {
                res += hget(&dp[i], diff, 0);
                hadd(&dp[j], diff, 1);
            }
        }
    }
    int out = (int)res;
    for (int i = 0; i < ASize; i++) hfree(&dp[i]);
    free(dp);
    return out;
}

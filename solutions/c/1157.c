// 1157. Online Majority Element In Subarray
#include "common.h"

// 初始化：dp[v] = 元素 v 在数组中所有出现位置（递增）。
// occur = 按出现频率从高到低排序的 (频率, 值)。查询时枚举 occur，
// 频率 < threshold 即停；用二分在 dp[v] 中统计 [left,right] 内的个数。
typedef struct {
    int n;
    // dp 用数组线性表存：values[] 与对应的有序位置串
    int* keys;    // 去重后的元素值
    int* kpos;    // 每个 key 的起始下标
    int* kcnt;    // 每个 key 的位置个数
    int* allpos;  // 拼接后的位置数组（每段内部递增）
    int kn;
    // occur 排序后的频率/值
    int* occFreq;
    int* occKey;
    int occN;
} MajorityChecker;

static int lower_bound_arr(int* a, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) { int m = (lo + hi) / 2; if (a[m] < x) lo = m + 1; else hi = m; }
    return lo;
}
static int upper_bound_arr(int* a, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) { int m = (lo + hi) / 2; if (a[m] <= x) lo = m + 1; else hi = m; }
    return lo;
}

MajorityChecker* majorityCheckerCreate(int* arr, int arrSize) {
    MajorityChecker* o = (MajorityChecker*)malloc(sizeof(MajorityChecker));
    o->n = arrSize;
    // 收集去重 keys
    o->keys = (int*)malloc(sizeof(int) * arrSize);
    o->kpos = (int*)malloc(sizeof(int) * arrSize);
    o->kcnt = (int*)calloc(arrSize, sizeof(int));
    o->kn = 0;
    for (int i = 0; i < arrSize; i++) {
        int found = -1;
        for (int k = 0; k < o->kn; k++) if (o->keys[k] == arr[i]) { found = k; break; }
        if (found < 0) {
            o->keys[o->kn] = arr[i];
            o->kpos[o->kn] = i;      // 暂存：起始等于第一次位置
            o->kcnt[o->kn] = 1;
            o->kn++;
        } else {
            o->kcnt[found]++;
        }
    }
    // allpos 总长 = arrSize，逐 key 收集位置
    o->allpos = (int*)malloc(sizeof(int) * arrSize);
    // 记录每个 key 在 allpos 中的写入游标
    int* cur = (int*)malloc(sizeof(int) * o->kn);
    int off = 0;
    for (int k = 0; k < o->kn; k++) { o->kpos[k] = off; off += o->kcnt[k]; cur[k] = 0; }
    // 重新遍历 arr 填位置
    for (int i = 0; i < arrSize; i++) {
        for (int k = 0; k < o->kn; k++) if (o->keys[k] == arr[i]) { o->allpos[o->kpos[k] + cur[k]] = i; cur[k]++; break; }
    }
    free(cur);
    // occur 排序：频率从高到低
    o->occFreq = (int*)malloc(sizeof(int) * o->kn);
    o->occKey = (int*)malloc(sizeof(int) * o->kn);
    for (int k = 0; k < o->kn; k++) { o->occFreq[k] = o->kcnt[k]; o->occKey[k] = o->keys[k]; }
    // 选择排序（频率降序），规模 O(kn^2)，与 Python sorted(reverse=True) 语义一致
    for (int i = 0; i < o->kn; i++)
        for (int j = i + 1; j < o->kn; j++)
            if (o->occFreq[j] > o->occFreq[i]) {
                int tf = o->occFreq[i]; o->occFreq[i] = o->occFreq[j]; o->occFreq[j] = tf;
                int tk = o->occKey[i]; o->occKey[i] = o->occKey[j]; o->occKey[j] = tk;
            }
    o->occN = o->kn;
    return o;
}

int majorityCheckerQuery(MajorityChecker* o, int left, int right, int threshold) {
    for (int i = 0; i < o->occN; i++) {
        if (o->occFreq[i] < threshold) break;
        int k = -1;
        for (int t = 0; t < o->kn; t++) if (o->keys[t] == o->occKey[i]) { k = t; break; }
        int* l = o->allpos + o->kpos[k];
        int n = o->kcnt[k];
        int lo = lower_bound_arr(l, n, left);
        int hi = upper_bound_arr(l, n, right);
        if (hi - lo >= threshold) return o->occKey[i];
    }
    return -1;
}

void majorityCheckerFree(MajorityChecker* o) {
    free(o->keys); free(o->kpos); free(o->kcnt); free(o->allpos);
    free(o->occFreq); free(o->occKey);
    free(o);
}

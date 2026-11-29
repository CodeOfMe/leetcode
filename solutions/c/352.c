// 352. Data Stream as Disjoint Intervals (忠实移植 python3/352.py)
// 维护排序的 starts/ends 数组（首尾放 INT_MIN/INT_MAX 哨兵，对应 Python 的 ±inf），
// 外加 used 哈希集合去重。addNum 用二分定位插入位置并按相邻关系合并区间。
#include "common.h"

typedef struct {
    int* starts; int nStarts; int capStarts;
    int* ends;   int nEnds;   int capEnds;
    int ukey[8192]; int uval[8192]; // used 集合：开放寻址，uval==0 空槽
} SummaryRanges;

static unsigned int sr_hash(int k) { return (unsigned int)k % 8192u; }

// 在 used 集合中定位槽位
static int used_slot(SummaryRanges* o, int k) {
    unsigned int p = sr_hash(k);
    while (o->uval[p] != 0 && o->ukey[p] != k) p = (p + 1) % 8192u;
    return (int)p;
}

// 等价于 bisect_left(starts, val)：返回第一个 >= val 的下标
static int lower_bound(const int* a, int n, int val) {
    int lo = 0, hi = n;
    while (lo < hi) { int m = (lo + hi) / 2; if (a[m] < val) lo = m + 1; else hi = m; }
    return lo;
}

SummaryRanges* summaryRangesCreate() {
    SummaryRanges* o = (SummaryRanges*)malloc(sizeof(SummaryRanges));
    o->capStarts = o->capEnds = 16;
    o->starts = (int*)malloc(sizeof(int) * o->capStarts);
    o->ends   = (int*)malloc(sizeof(int) * o->capEnds);
    // 哨兵：对应 Python 的 [-inf, inf]
    o->starts[0] = INT_MIN; o->ends[0] = INT_MIN;
    o->starts[1] = INT_MAX; o->ends[1] = INT_MAX;
    o->nStarts = o->nEnds = 2;
    for (int i = 0; i < 8192; i++) o->uval[i] = 0;
    return o;
}

void summaryRangesAddNum(SummaryRanges* o, int val) {
    int s = used_slot(o, val);
    if (o->uval[s] != 0) return;   // val 已存在
    o->ukey[s] = val; o->uval[s] = 1;

    int i = lower_bound(o->starts, o->nStarts, val) - 1;
    if (o->ends[i] + 1 == val && val + 1 == o->starts[i + 1]) {
        // val 正好填补两个区间之间的间隙，合并
        memmove(&o->starts[i + 1], &o->starts[i + 2], sizeof(int) * (o->nStarts - i - 2));
        o->nStarts--;
        memmove(&o->ends[i], &o->ends[i + 1], sizeof(int) * (o->nEnds - i - 1));
        o->nEnds--;
    } else if (o->ends[i] + 1 == val) {
        o->ends[i] += 1;          // 紧邻当前区间结束点
    } else if (o->starts[i + 1] == val + 1) {
        o->starts[i + 1] -= 1;    // 紧邻下一个区间起始点
    } else if (val > o->ends[i]) {
        // 独立新区间，插入到 i+1
        if (o->nStarts == o->capStarts) { o->capStarts *= 2; o->starts = (int*)realloc(o->starts, sizeof(int) * o->capStarts); }
        if (o->nEnds == o->capEnds)   { o->capEnds *= 2;   o->ends   = (int*)realloc(o->ends, sizeof(int) * o->capEnds); }
        memmove(&o->starts[i + 2], &o->starts[i + 1], sizeof(int) * (o->nStarts - i - 1));
        o->starts[i + 1] = val; o->nStarts++;
        memmove(&o->ends[i + 2], &o->ends[i + 1], sizeof(int) * (o->nEnds - i - 1));
        o->ends[i + 1] = val; o->nEnds++;
    }
}

int** summaryRangesGetIntervals(SummaryRanges* o, int* returnSize, int** returnColumnSizes) {
    int m = o->nStarts - 2;        // 去掉首尾哨兵
    int** res = (int**)malloc(sizeof(int*) * (m > 0 ? m : 1));
    *returnColumnSizes = (int*)malloc(sizeof(int) * (m > 0 ? m : 1));
    for (int j = 0; j < m; j++) {
        res[j] = (int*)malloc(sizeof(int) * 2);
        res[j][0] = o->starts[j + 1];
        res[j][1] = o->ends[j + 1];
        (*returnColumnSizes)[j] = 2;
    }
    *returnSize = m;
    return res;
}

void summaryRangesFree(SummaryRanges* o) {
    free(o->starts); free(o->ends); free(o);
}

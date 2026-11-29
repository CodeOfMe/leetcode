// 871. Minimum Number of Refueling Stops
#include "common.h"

// 状态元素 (refill, -fuel, pos, index)，按 refill 作小顶堆，忠实还原 Python 的堆解法
typedef struct { int refill; long long negFuel; int pos; int index; } RNode;

static int cmpNode(RNode a, RNode b) { return a.refill < b.refill; }
static void rpush(RNode* h, int* sz, RNode v) {
    int i = (*sz)++;
    h[i] = v;
    while (i > 0) { int p = (i - 1) / 2; if (!cmpNode(h[i], h[p])) break; RNode t = h[p]; h[p] = h[i]; h[i] = t; i = p; }
}
static RNode rpop(RNode* h, int* sz) {
    RNode top = h[0]; h[0] = h[--(*sz)];
    int i = 0;
    while (1) {
        int l = 2*i+1, r = 2*i+2, s = i;
        if (l < *sz && cmpNode(h[l], h[s])) s = l;
        if (r < *sz && cmpNode(h[r], h[s])) s = r;
        if (s == i) break;
        RNode t = h[s]; h[s] = h[i]; h[i] = t; i = s;
    }
    return top;
}

// memo 用两个并行数组记录已处理的 (index, refill) 组合
static int memoIdx[1000000];
static int memoRefill[1000000];
static int memoSize;
static bool seen(int index, int refill) {
    long long key = (long long)index * 100000 + refill;
    for (int i = 0; i < memoSize; i++)
        if ((long long)memoIdx[i] * 100000 + memoRefill[i] == key) return true;
    if (memoSize < 1000000) { memoIdx[memoSize] = index; memoRefill[memoSize] = refill; memoSize++; }
    return false;
}

// 返回到达 target 所需的最少加油次数，不可达返回 -1
int minRefuelStops(int target, int startFuel, int** stations, int stationsSize, int* stationsColSize) {
    RNode* heap = (RNode*)malloc(sizeof(RNode) * 2000000);
    int sz = 0;
    memoSize = 0;
    RNode start; start.refill = 0; start.negFuel = -(long long)startFuel; start.pos = 0; start.index = 0;
    rpush(heap, &sz, start);
    int n = stationsSize;

    while (sz > 0) {
        RNode cur = rpop(heap, &sz);
        long long fuel = -(cur.negFuel);
        int refill = cur.refill, pos = cur.pos, index = cur.index;

        if (index == n && fuel - (target - pos) >= 0) { free(heap); return refill; }
        else {
            int sPos = stations[index][0];
            int add = stations[index][1];
            if (!seen(index, refill) && fuel - (sPos - pos) >= 0) {
                // 选择加油
                RNode r1; r1.refill = refill + 1;
                r1.negFuel = -(fuel - (sPos - pos) + add); r1.pos = sPos; r1.index = index + 1;
                rpush(heap, &sz, r1);
                // 选择不加油
                RNode r2; r2.refill = refill;
                r2.negFuel = -(fuel - (sPos - pos)); r2.pos = sPos; r2.index = index + 1;
                rpush(heap, &sz, r2);
            }
        }
    }
    free(heap);
    return -1;
}

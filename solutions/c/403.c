// 403. Frog Jump
#include "common.h"

// 记忆化搜索：frog(unit, last) 表示当前在 unit、上一次跳了 last 步，能否跳到终点。
// 尝试 last-1、last、last+1 三种步长（须 >0 且落点在石头上）。用哈希集合存石头，
// 用开放寻址哈希表缓存 (unit,last) 的结果。起点必须是 1。
static const int HSZ = 1 << 15;

typedef struct { int unit; int last; int val; int used; } Memo;

static unsigned long long mkkey(int unit, int last) {
    return ((unsigned long long)unit << 20) | (unsigned long long)last;
}

static int stone_has(int* stones, int n, int x) {
    for (int i = 0; i < n; i++) if (stones[i] == x) return 1;
    return 0;
}

static Memo* memo;

static int dfs(int* stones, int n, int target, int unit, int last) {
    if (unit == target) return 1;
    unsigned long long key = mkkey(unit, last);
    unsigned long long p = key % HSZ;
    while (memo[p].used) {
        if (memo[p].unit == unit && memo[p].last == last) return memo[p].val;
        p = (p + 1) % HSZ;
    }
    int res = 0;
    for (int d = -1; d <= 1 && !res; d++) {
        int move = last + d;
        if (move > 0 && stone_has(stones, n, unit + move))
            res = dfs(stones, n, target, unit + move, move);
    }
    memo[p].unit = unit; memo[p].last = last; memo[p].val = res; memo[p].used = 1;
    return res;
}

bool canCross(int* stones, int stonesSize) {
    if (stonesSize == 0) return false;
    if (!stone_has(stones, stonesSize, 1)) return false;
    memo = (Memo*)calloc(HSZ, sizeof(Memo));
    int target = stones[stonesSize - 1];
    int ans = dfs(stones, stonesSize, target, 1, 1);
    free(memo);
    return ans;
}

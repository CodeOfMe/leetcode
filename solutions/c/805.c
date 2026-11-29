// 805. Split Array With Same Average
#include "common.h"

// 记忆化搜索：find(target,k,i) 表示能否从 A[i:] 里选 k 个数凑出 target。
// not_found 记录某 (target,k) 失败时的最小起点 i，用于剪枝。
// 由于只在 s*i % n == 0 时调用，target 实际为整数，这里用 int 表达。
typedef struct { int target, k, i; } Memo;
static Memo* g_memo;
static int g_memoSize, g_memoCap;
static int* g_A;
static int g_nA;
static int g_INF;

static bool find(int target, int k, int i) {
    // 查 not_found：若某 (target,k) 记录的起点 <= i，则必然失败
    for (int m = 0; m < g_memoSize; m++) {
        if (g_memo[m].target == target && g_memo[m].k == k && g_memo[m].i <= i) return false;
    }
    if (k == 0) return target == 0;
    if (k + i > g_nA) return false;
    bool res = find(target - g_A[i], k - 1, i + 1) || find(target, k, i + 1);
    if (!res) {
        // not_found[(target,k)] = min(existing, i)
        int idx = -1;
        for (int m = 0; m < g_memoSize; m++) {
            if (g_memo[m].target == target && g_memo[m].k == k) { idx = m; break; }
        }
        if (idx == -1) {
            if (g_memoSize == g_memoCap) {
                g_memoCap = g_memoCap ? g_memoCap * 2 : 64;
                g_memo = (Memo*)realloc(g_memo, sizeof(Memo) * g_memoCap);
            }
            g_memo[g_memoSize].target = target;
            g_memo[g_memoSize].k = k;
            g_memo[g_memoSize].i = i < g_INF ? i : g_INF;
            g_memoSize++;
        } else if (i < g_memo[idx].i) {
            g_memo[idx].i = i < g_INF ? i : g_INF;
        }
    }
    return res;
}

bool splitArraySameAverage(int* A, int ASize) {
    g_A = A; g_nA = ASize;
    g_memo = NULL; g_memoSize = 0; g_memoCap = 0;
    g_INF = ASize;
    int s = 0;
    for (int i = 0; i < ASize; i++) s += A[i];
    bool ans = false;
    for (int i = 1; i <= ASize / 2 && !ans; i++) {
        if ((s * i) % ASize == 0) {
            if (find((s * i) / ASize, i, 0)) ans = true;
        }
    }
    free(g_memo);
    return ans;
}

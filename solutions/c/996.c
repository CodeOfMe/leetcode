// 996. Number of Squareful Arrays
#include "common.h"

// 值域上限（LeetCode 约束 A[i] <= 5000）。用 cnt[value] 做多重计数，
// adj[a][b] 标记 a+b 是否为完全平方，回溯统计合法排列数（同值不重复展开）。
#define MAXV 5001

static int g_cnt[MAXV];
static unsigned char g_adj[MAXV][MAXV];
static int g_numVals;
static int g_vals[MAXV];
static long long g_res;

static bool is_square(long long s) {
    long long r = (long long)(sqrt((double)s) + 0.5);
    return r * r == s;
}

static void dfs(int num) {
    // 是否所有元素都用完
    int remaining = 0;
    for (int v = 0; v < g_numVals; v++) remaining += g_cnt[g_vals[v]];
    if (remaining == 0) { g_res += 1; }
    for (int v = 0; v < g_numVals; v++) {
        int nw = g_vals[v];
        if (g_adj[num][nw] && g_cnt[nw] > 0) {
            g_cnt[nw] -= 1;
            dfs(nw);
            g_cnt[nw] += 1;
        }
    }
}

int numSquarefulPerms(int* A, int ASize) {
    memset(g_cnt, 0, sizeof(g_cnt));
    memset(g_adj, 0, sizeof(g_adj));
    g_res = 0;
    g_numVals = 0;
    for (int i = 0; i < ASize; i++) {
        if (g_cnt[A[i]] == 0) g_vals[g_numVals++] = A[i];
        g_cnt[A[i]] += 1;
    }
    // 构建邻接关系（按不同值去重，等价 Python 用 set 的 nex）
    for (int x = 0; x < g_numVals; x++)
        for (int y = 0; y < g_numVals; y++)
            if (is_square((long long)g_vals[x] + g_vals[y]))
                g_adj[g_vals[x]][g_vals[y]] = 1;

    // 从每个不同值出发
    for (int x = 0; x < g_numVals; x++) {
        int a = g_vals[x];
        g_cnt[a] -= 1;
        dfs(a);
        g_cnt[a] += 1;
    }
    return (int)g_res;
}

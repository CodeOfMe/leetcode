// 664. Strange Printer
#include "common.h"

static int *g_memo;
static int g_n;
static char *g_s;

static inline int MIDX(int i, int j) { return i * g_n + j; }

// 区间 DP 带记忆化，求打印 s[i..j] 的最少操作次数
static int dp(int i, int j) {
    if (i > j) return 0;
    int *cell = &g_memo[MIDX(i, j)];
    if (*cell != -1) return *cell;
    int ans = dp(i + 1, j) + 1;
    for (int k = i + 1; k <= j; k++) {
        if (g_s[k] == g_s[i]) {
            int cand = dp(i, k - 1) + dp(k + 1, j);
            if (cand < ans) ans = cand;
        }
    }
    *cell = ans;
    return ans;
}

int strangePrinter(char *s) {
    g_s = s;
    g_n = (int)strlen(s);
    if (g_n == 0) return 0;
    g_memo = (int *)malloc(sizeof(int) * g_n * g_n);
    for (int t = 0; t < g_n * g_n; t++) g_memo[t] = -1;
    int res = dp(0, g_n - 1);
    free(g_memo);
    return res;
}

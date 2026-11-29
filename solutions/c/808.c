// 808. Soup Servings
#include "common.h"

// 记忆化 DFS 求概率：四种倒汤情况等概率。N 较大时结果趋近 1。
typedef struct { int a, b; double v; bool used; } Cell;
static Cell* g_cache;
static int g_cacheSize;

static double dfs(int a, int b) {
    for (int i = 0; i < g_cacheSize; i++) {
        if (g_cache[i].used && g_cache[i].a == a && g_cache[i].b == b) return g_cache[i].v;
    }
    double v;
    if (a <= 0 || b <= 0) {
        if (a < b) v = 1.0;
        else if (a == b) v = 0.5;
        else v = 0.0;
    } else {
        v = 0.25 * (dfs(a - 100, b) + dfs(a - 75, b - 25) + dfs(a - 50, b - 50) + dfs(a - 25, b - 75));
    }
    // 存入 visited
    for (int i = 0; i < g_cacheSize; i++) {
        if (!g_cache[i].used) {
            g_cache[i].a = a; g_cache[i].b = b; g_cache[i].v = v; g_cache[i].used = true;
            return v;
        }
    }
    return v;
}

// 返回四舍五入到 5 位小数（模仿 Python round(x,5)）。
static double round5(double x) {
    return floor(x * 100000.0 + 0.5) / 100000.0;
}

double soupServings(int n) {
    if (n > 4800) return 1.0;
    // 状态空间大小约 ((n/25)+1)^2，预留足够格子
    int cells = (n / 25 + 2) * (n / 25 + 2) + 16;
    g_cache = (Cell*)calloc(cells, sizeof(Cell));
    g_cacheSize = cells;
    double ans = round5(dfs(n, n));
    free(g_cache);
    return ans;
}

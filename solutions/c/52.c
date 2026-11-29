// 52. N-Queens II
#include "common.h"

static int g_n;
static int g_res;

// 深度优先搜索：i 当前行，l/r 左右斜线掩码，m 列占用状态
static void dfs(int i, int* l, int* r, int* m) {
    if (i == g_n) {
        g_res += 1;
        return;
    }
    // 更新左斜线掩码：整体左移并补 0
    for (int j = 0; j < g_n - 1; j++) l[j] = l[j + 1];
    l[g_n - 1] = 0;
    // 更新右斜线掩码：整体右移并补 0
    for (int j = g_n - 1; j > 0; j--) r[j] = r[j - 1];
    r[0] = 0;
    for (int j = 0; j < g_n; j++) {
        if (m[j] == 0 && l[j] == 0 && r[j] == 0) {
            m[j] = l[j] = r[j] = 1;
            dfs(i + 1, l, r, m);
            m[j] = l[j] = r[j] = 0;
        }
    }
}

int totalNQueens(int n) {
    g_n = n; g_res = 0;
    int* l = (int*)calloc(n, sizeof(int));
    int* r = (int*)calloc(n, sizeof(int));
    int* m = (int*)calloc(n, sizeof(int));
    dfs(0, l, r, m);
    free(l); free(r); free(m);
    return g_res;
}

// 474. Ones And Zeroes
#include "common.h"

// DFS：st 为剩余可用字符串计数，zeros/ones 为剩余 0/1 配额，cnt 为已选数量。
// 忠实还原 Python：用 (zeros,ones,cnt) 作为记忆键避免重复计算。
static int* g_st;     // 每个去重字符串的剩余计数
static int* g_c0;     // 每个去重字符串的 0 个数
static int* g_c1;     // 每个去重字符串的 1 个数
static int g_u;       // 去重字符串个数
static int g_m, g_n, g_total;
static int g_res;
static bool* g_memo;  // 三维展平: (zeros,ones,cnt)

static inline bool seen(int z, int o, int c) {
    return g_memo[(z * (g_n + 1) + o) * (g_total + 1) + c];
}
static inline void mark(int z, int o, int c) {
    g_memo[(z * (g_n + 1) + o) * (g_total + 1) + c] = true;
}

static void dfs(int zeros, int ones, int cnt) {
    if (!seen(zeros, ones, cnt)) {
        if (cnt > g_res) g_res = cnt;
        if (zeros || ones) {
            for (int i = 0; i < g_u; i++) {
                if (g_st[i] && g_c0[i] <= zeros && g_c1[i] <= ones) {
                    g_st[i] -= 1;
                    dfs(zeros - g_c0[i], ones - g_c1[i], cnt + 1);
                    g_st[i] += 1;
                }
            }
        }
        mark(zeros, ones, cnt);
    }
}

int findMaxForm(char** strs, int strsSize, int m, int n) {
    // 去重字符串并统计每个串中 0/1 个数
    char** u = (char**)malloc(sizeof(char*) * (strsSize > 0 ? strsSize : 1));
    g_c0 = (int*)malloc(sizeof(int) * (strsSize > 0 ? strsSize : 1));
    g_c1 = (int*)malloc(sizeof(int) * (strsSize > 0 ? strsSize : 1));
    g_st = (int*)malloc(sizeof(int) * (strsSize > 0 ? strsSize : 1));
    g_u = 0;
    for (int i = 0; i < strsSize; i++) {
        int pos = -1;
        for (int j = 0; j < g_u; j++) if (strcmp(u[j], strs[i]) == 0) { pos = j; break; }
        if (pos < 0) {
            pos = g_u;
            u[g_u] = strs[i];
            int z = 0, o = 0;
            for (const char* p = strs[i]; *p; p++) { if (*p == '0') z++; else if (*p == '1') o++; }
            g_c0[g_u] = z; g_c1[g_u] = o; g_st[g_u] = 0; g_u++;
        }
        g_st[pos] += 1; // Counter(strs) 的计数
    }
    g_m = m; g_n = n; g_total = strsSize; g_res = 0;
    g_memo = (bool*)calloc((size_t)(m + 1) * (n + 1) * (strsSize + 1), sizeof(bool));
    dfs(m, n, 0);
    free(u); free(g_c0); free(g_c1); free(g_st); free(g_memo);
    return g_res;
}

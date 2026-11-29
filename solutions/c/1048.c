// 1048. Longest String Chain
#include "common.h"

// 前驱图：字符串以 id 表示，graph[u] 存可由 u 扩展出的后继。DFS + memo。
static char** g_words;
static int g_n;
static int** g_graph;
static int* g_gsz;
static int* g_memo;

static int dfs(int u) {
    if (g_memo[u] != 0) return g_memo[u];
    int best = 1;
    for (int t = 0; t < g_gsz[u]; t++) {
        int v = g_graph[u][t];
        int c = 1 + dfs(v);
        if (c > best) best = c;
    }
    return g_memo[u] = best;
}

int longestStrChain(char** words, int wordsSize) {
    g_words = words; g_n = wordsSize;
    int* len = (int*)malloc(sizeof(int) * wordsSize);
    for (int i = 0; i < wordsSize; i++) len[i] = (int)strlen(words[i]);

    // 按长度分组
    int maxlen = 0;
    for (int i = 0; i < wordsSize; i++) if (len[i] > maxlen) maxlen = len[i];
    int** byLen = (int**)malloc(sizeof(int*) * (maxlen + 2));
    int* blcnt = (int*)calloc(maxlen + 2, sizeof(int));
    int* blfill = (int*)calloc(maxlen + 2, sizeof(int));
    for (int i = 0; i < wordsSize; i++) blcnt[len[i]]++;
    for (int l = 0; l <= maxlen; l++) byLen[l] = (int*)malloc(sizeof(int) * (blcnt[l] + 1));
    for (int i = 0; i < wordsSize; i++) byLen[len[i]][blfill[len[i]]++] = i;

    // 前驱图
    g_graph = (int**)calloc(wordsSize, sizeof(int*));
    g_gsz = (int*)calloc(wordsSize, sizeof(int));
    for (int u = 0; u < wordsSize; u++) {
        int L = len[u];
        if (L + 1 > maxlen) continue;
        int cnt = 0;
        // 先数
        for (int t = 0; t < blcnt[L + 1]; t++) {
            int v = byLen[L + 1][t];
            for (int k = 0; k <= L; k++) {
                int ok = 1;
                int m = 0;
                for (int c = 0; c < len[v]; c++) {
                    if (c == k) continue;
                    if (words[v][c] != words[u][m++]) { ok = 0; break; }
                }
                if (ok) { cnt++; break; }
            }
        }
        g_graph[u] = (int*)malloc(sizeof(int) * (cnt + 1));
        for (int t = 0; t < blcnt[L + 1]; t++) {
            int v = byLen[L + 1][t];
            for (int k = 0; k <= L; k++) {
                int ok = 1, m = 0;
                for (int c = 0; c < len[v]; c++) {
                    if (c == k) continue;
                    if (words[v][c] != words[u][m++]) { ok = 0; break; }
                }
                if (ok) { g_graph[u][g_gsz[u]++] = v; break; }
            }
        }
    }

    g_memo = (int*)calloc(wordsSize, sizeof(int));
    int ans = 0;
    for (int i = 0; i < wordsSize; i++) {
        int c = dfs(i);
        if (c > ans) ans = c;
    }

    for (int i = 0; i < wordsSize; i++) free(g_graph[i]);
    free(g_graph); free(g_gsz); free(g_memo);
    for (int l = 0; l <= maxlen; l++) free(byLen[l]);
    free(byLen); free(blcnt); free(blfill); free(len);
    return ans;
}

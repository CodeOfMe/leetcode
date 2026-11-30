// 399. Evaluate Division
#include "common.h"
#include <string.h>
#include <stdio.h>

// 把变量看作节点、比值看作有向边，构图后从每个未访问变量出发做 DFS，
// 记录任意可达变量对的比值。忠实移植 Python 里 explore 的递归思路。

// 字符串 -> double 的开放寻址哈希表
typedef struct { char* key; double val; int used; } SDPair;
typedef struct { SDPair* slots; int cap; } SDMap;
// 字符串 -> 邻居列表
typedef struct { char* key; char** list; int len; int cap; int used; } ESlot;
typedef struct { ESlot* slots; int cap; } EMap;

#define LEET_TBL 8192

static unsigned long fnv(const char* s) {
    unsigned long h = 1469598103934665603ULL;
    for (; *s; s++) { h ^= (unsigned char)*s; h *= 1099511628211ULL; }
    return h;
}
static double* sd_get(SDMap* m, const char* k) {
    unsigned long p = fnv(k) % m->cap;
    while (m->slots[p].used) {
        if (strcmp(m->slots[p].key, k) == 0) return &m->slots[p].val;
        p = (p + 1) % m->cap;
    }
    return NULL;
}
static void sd_set(SDMap* m, const char* k, double v) {
    unsigned long p = fnv(k) % m->cap;
    while (m->slots[p].used) {
        if (strcmp(m->slots[p].key, k) == 0) { m->slots[p].val = v; return; }
        p = (p + 1) % m->cap;
    }
    m->slots[p].used = 1; m->slots[p].key = strdup(k); m->slots[p].val = v;
}
static void sd_init(SDMap* m) { m->cap = LEET_TBL; m->slots = (SDPair*)calloc(LEET_TBL, sizeof(SDPair)); }
static void e_init(EMap* m) { m->cap = LEET_TBL; m->slots = (ESlot*)calloc(LEET_TBL, sizeof(ESlot)); }
static void e_add(EMap* m, const char* k, const char* nb) {
    unsigned long p = fnv(k) % m->cap;
    while (m->slots[p].used && strcmp(m->slots[p].key, k) != 0) p = (p + 1) % m->cap;
    ESlot* s = &m->slots[p];
    if (!s->used) { s->used = 1; s->key = strdup(k); s->cap = 4; s->len = 0; s->list = (char**)malloc(4 * sizeof(char*)); }
    if (s->len == s->cap) { s->cap *= 2; s->list = (char**)realloc(s->list, s->cap * sizeof(char*)); }
    s->list[s->len++] = strdup(nb);
}
static char** e_get(EMap* m, const char* k, int* len) {
    unsigned long p = fnv(k) % m->cap;
    while (m->slots[p].used) {
        if (strcmp(m->slots[p].key, k) == 0) { *len = m->slots[p].len; return m->slots[p].list; }
        p = (p + 1) % m->cap;
    }
    *len = 0; return NULL;
}
// 变量名短且不含 \x01，用分隔符拼成 pair key
static char* mkpair(const char* a, const char* b) {
    size_t n = strlen(a) + strlen(b) + 2;
    char* t = (char*)malloc(n);
    sprintf(t, "%s\x01%s", a, b);
    return t;
}

static EMap g_edges;
static SDMap g_vals, g_results;
static char** g_path; static int g_pn, g_pcap;

static int path_contains(const char* s) {
    for (int i = 0; i < g_pn; i++) if (strcmp(g_path[i], s) == 0) return 1;
    return 0;
}
static void path_add(const char* s) {
    if (g_pn == g_pcap) { g_pcap = g_pcap ? g_pcap * 2 : 8; g_path = (char**)realloc(g_path, g_pcap * sizeof(char*)); }
    g_path[g_pn++] = strdup(s);
}
static void path_remove(const char* s) {
    for (int i = 0; i < g_pn; i++) if (strcmp(g_path[i], s) == 0) { free(g_path[i]); g_path[i] = g_path[g_pn - 1]; g_pn--; return; }
}

// 递归查找两个变量之间的比值：results[(x,y)] = r；向 y 的邻居 z 扩展。
static void explore(const char* x, const char* y, double r) {
    char* k = mkpair(x, y); sd_set(&g_results, k, r); free(k);
    int len = 0; char** nb = e_get(&g_edges, y, &len);
    for (int i = 0; i < len; i++) {
        const char* z = nb[i];
        if (!path_contains(z)) {
            char* kyz = mkpair(y, z); double rr = r * (*sd_get(&g_vals, kyz)); free(kyz);
            char* xz = mkpair(x, z); sd_set(&g_results, xz, rr); free(xz);
            char* zx = mkpair(z, x); sd_set(&g_results, zx, 1.0 / rr); free(zx);
            path_add(z); explore(x, z, rr); path_remove(z);
        }
    }
}

double* calcEquation(char*** equations, int equationsSize, int* equationsColSize,
                     double* values, int valuesSize, char*** queries, int queriesSize,
                     int* queriesColSize, int* returnSize) {
    (void)equationsColSize; (void)valuesSize; (void)queriesColSize;
    e_init(&g_edges); sd_init(&g_vals); sd_init(&g_results);
    g_path = NULL; g_pn = 0; g_pcap = 0;

    // 构建图结构与比值字典
    for (int i = 0; i < equationsSize; i++) {
        const char* a = equations[i][0];
        const char* b = equations[i][1];
        e_add(&g_edges, a, b);
        e_add(&g_edges, b, a);
        char* ab = mkpair(a, b); sd_set(&g_vals, ab, values[i]); free(ab);
        char* ba = mkpair(b, a); sd_set(&g_vals, ba, 1.0 / values[i]); free(ba);
    }

    // 遍历每个方程中的变量，对未访问者做一次 explore
    SDMap visited; sd_init(&visited);
    for (int i = 0; i < equationsSize; i++) {
        for (int j = 0; j < 2; j++) {
            const char* p = equations[i][j];
            if (sd_get(&visited, p) == NULL) {
                sd_set(&visited, p, 0);
                path_add(p); explore(p, p, 1.0); path_remove(p);
            }
        }
    }

    double* res = (double*)malloc(sizeof(double) * queriesSize);
    for (int i = 0; i < queriesSize; i++) {
        char* qk = mkpair(queries[i][0], queries[i][1]);
        double* v = sd_get(&g_results, qk);
        res[i] = v ? *v : -1.0;
        free(qk);
    }
    free(visited.slots);
    *returnSize = queriesSize;
    return res;
}

// 1202. Smallest String With Swaps
#include "common.h"

static int parent[100005];
static int findp(int x) {
    if (x != parent[x]) parent[x] = findp(parent[x]); // 路径压缩
    return parent[x];
}
static void unionp(int x, int y) { parent[findp(x)] = findp(y); }

static int cmp_char(const void* x, const void* y) {
    return (*(const char*)x) - (*(const char*)y);
}

// 并查集按连通分量收集字符，排序后按位置取最小字符
char* smallestStringWithSwaps(char* s, int** pairs, int pairsSize, int* pairsColSize) {
    int n = strlen(s);
    for (int i = 0; i < n; i++) parent[i] = i;
    for (int i = 0; i < pairsSize; i++)
        unionp(pairs[i][0], pairs[i][1]);

    // 每个根收集其连通分量的字符
    char** comp = (char**)malloc(sizeof(char*) * n);
    int* clen = (int*)calloc(n, sizeof(int));
    int* ccap = (int*)calloc(n, sizeof(int));
    for (int i = 0; i < n; i++) {
        int r = findp(i);
        if (clen[r] == ccap[r]) {
            ccap[r] = ccap[r] ? ccap[r] * 2 : 4;
            comp[r] = (char*)realloc(comp[r], ccap[r]);
        }
        comp[r][clen[r]++] = s[i];
    }
    // 每个连通分量字符升序排序
    for (int i = 0; i < n; i++)
        if (clen[i] > 0) qsort(comp[i], clen[i], sizeof(char), cmp_char);

    char* res = (char*)malloc(n + 1);
    int* idx = (int*)calloc(n, sizeof(int));
    for (int i = 0; i < n; i++) {
        int r = findp(i);
        res[i] = comp[r][idx[r]++];
    }
    res[n] = 0;
    for (int i = 0; i < n; i++) if (comp[i]) free(comp[i]);
    free(comp); free(clen); free(ccap); free(idx);
    return res;
}

// 924. Minimize Malware Spread
#include "common.h"

static int** g_graph;
static int g_n;
static int g_initials[300];   // 标记是否初始感染
static int g_nodes[300];      // dfs 访问集

static void dfs(int i) {
    g_nodes[i] = 1;
    for (int j = 0; j < g_n; j++) {
        if (g_graph[i][j] && !g_nodes[j]) dfs(j);
    }
}

// 找到移除后能减少最多感染节点的初始节点；若无则返回最小的初始节点
int minMalwareSpread(int** graph, int graphSize, int* graphColSize, int* initial, int initialSize) {
    (void)graphColSize;
    g_graph = graph; g_n = graphSize;
    for (int i = 0; i < g_n; i++) g_initials[i] = 0;
    for (int i = 0; i < initialSize; i++) g_initials[initial[i]] = 1;

    // rank: 连通分量大小 -> 该分量唯一初始感染节点列表（用最小节点表示）
    // 由于同大小可能多个，按 Python 语义 rank[size] 取首个（最小节点），用 map<size,minnode>
    static int rankSize[300], rankNode[300]; int rlen = 0;
    for (int i = 0; i < rlen; i++) {}

    // 遍历排序后的唯一初始感染节点
    // 收集 unique initial 排序
    int uniq[300], un = 0;
    for (int i = 0; i < initialSize; i++) {
        int v = initial[i], dup = 0;
        for (int k = 0; k < un; k++) if (uniq[k] == v) dup = 1;
        if (!dup) uniq[un++] = v;
    }
    for (int a = 0; a < un; a++) for (int b = a + 1; b < un; b++) if (uniq[b] < uniq[a]) { int t = uniq[a]; uniq[a] = uniq[b]; uniq[b] = t; }

    rlen = 0;
    int minInit = uniq[0];
    for (int idx = 0; idx < un; idx++) {
        int node = uniq[idx];
        for (int i = 0; i < g_n; i++) g_nodes[i] = 0;
        dfs(node);
        // 检查当前节点是否是该连通分量内唯一的初始感染节点
        int initCount = 0;
        for (int i = 0; i < g_n; i++) if (g_nodes[i] && g_initials[i]) initCount++;
        if (initCount == 1) {
            int sz = 0;
            for (int i = 0; i < g_n; i++) if (g_nodes[i]) sz++;
            // 找 rank[sz] 是否已存在
            int found = -1;
            for (int r = 0; r < rlen; r++) if (rankSize[r] == sz) { found = r; break; }
            if (found == -1) { rankSize[rlen] = sz; rankNode[rlen] = node; rlen++; }
            // 否则保留首个（已是最小节点，因排序遍历）
        }
    }
    if (rlen == 0) return minInit;
    // max(rank) -> 最大 size 对应 node
    int best = rankNode[0], bestSz = rankSize[0];
    for (int r = 1; r < rlen; r++) if (rankSize[r] > bestSz) { bestSz = rankSize[r]; best = rankNode[r]; }
    return best;
}

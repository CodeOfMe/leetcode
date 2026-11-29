// 928. Minimize Malware Spread II
#include "common.h"

static int** g_graph; static int g_n;
static int g_initials[300];   // 是否初始感染
static int g_seen[300];       // 当前 dfs 访问集（对应 Python 闭包里的 seen）

// 返回 true 表示从 i 出发能到达的"未访问"区域内不含任何初始感染节点
static int dfs(int i) {
    g_seen[i] = 1;
    for (int j = 0; j < g_n; j++) {
        if (g_graph[i][j] && !g_seen[j]) {
            int cond = 0;
            if (g_initials[j]) cond = 1;
            else if (!dfs(j)) cond = 1;
            if (cond) return 0;   // any(...) 命中 -> not any 为假
        }
    }
    return 1;
}

// 找到移除后能减少最多感染节点的初始节点（移除后这些节点不再被感染）
int minMalwareSpread(int** graph, int graphSize, int* graphColSize, int* initial, int initialSize) {
    (void)graphColSize;
    g_graph = graph; g_n = graphSize;
    for (int i = 0; i < g_n; i++) g_initials[i] = 0;
    int minInit = initial[0];
    for (int i = 0; i < initialSize; i++) {
        g_initials[initial[i]] = 1;
        if (initial[i] < minInit) minInit = initial[i];
    }

    // 收集唯一初始节点并排序
    int uniq[300], un = 0;
    for (int i = 0; i < initialSize; i++) {
        int v = initial[i], dup = 0;
        for (int k = 0; k < un; k++) if (uniq[k] == v) dup = 1;
        if (!dup) uniq[un++] = v;
    }
    for (int a = 0; a < un; a++) for (int b = a + 1; b < un; b++) if (uniq[b] < uniq[a]) { int t = uniq[a]; uniq[a] = uniq[b]; uniq[b] = t; }

    int res = minInit, mx = 1;
    for (int idx = 0; idx < un; idx++) {
        int node = uniq[idx];
        int impact[300]; int impactCount = 0;
        for (int j = 0; j < g_n; j++) impact[j] = 0;
        for (int j = 0; j < g_n; j++) {
            for (int i = 0; i < g_n; i++) g_seen[i] = 0;  // seen = {node}
            g_seen[node] = 1;
            if (g_graph[node][j] && !g_initials[j] && dfs(j)) {
                for (int i = 0; i < g_n; i++)
                    if (g_seen[i] && !impact[i]) { impact[i] = 1; impactCount++; }
            }
        }
        if (impactCount > mx) { res = node; mx = impactCount; }
    }
    return res;
}

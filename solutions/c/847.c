// 847. Shortest Path Visiting All Nodes
#include "common.h"

// 多源 BFS：状态为 (节点, 已访问节点位掩码)。从每个节点出发，
// 第一次到达掩码全 1 的步数即答案。
static int key_hash(int state, int node, int nbits) {
    return ((state << 5) | node) % 131072;
}

int shortestPathLength(int** graph, int graphSize, int* graphColSize) {
    int final_state = (1 << graphSize) - 1;
    // 队列存 (node, steps, state)
    int* qn = (int*)malloc(sizeof(int) * 262144);
    int* qs = (int*)malloc(sizeof(int) * 262144);
    int* qst = (int*)malloc(sizeof(int) * 262144);
    int head = 0, tail = 0;
    for (int i = 0; i < graphSize; i++) {
        qn[tail] = i; qs[tail] = 0; qst[tail] = 1 << i; tail++;
    }
    // visited 集合：用开放寻址哈希存 (state,node)
    bool* vis = (bool*)calloc(131072, sizeof(bool));
    for (int i = 0; i < graphSize; i++) {
        int h = key_hash(1 << i, i, graphSize);
        while (vis[h]) h = (h + 1) % 131072;
        vis[h] = true;
    }

    int ans = 0;
    while (head < tail) {
        int node = qn[head], steps = qs[head], state = qst[head];
        head++;
        if (state == final_state) { ans = steps; break; }
        for (int c = 0; c < graphColSize[node]; c++) {
            int v = graph[node][c];
            int ns = state | (1 << v);
            int h = key_hash(ns, v, graphSize);
            while (vis[h]) h = (h + 1) % 131072;
            if (!vis[h]) {
                vis[h] = true;
                qn[tail] = v; qs[tail] = steps + 1; qst[tail] = ns; tail++;
            }
        }
    }
    free(qn); free(qs); free(qst); free(vis);
    return ans;
}

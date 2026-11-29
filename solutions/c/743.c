// 743. Network Delay Time
#include "common.h"

// 邻接表 + 优先队列（小顶堆）实现 Dijkstra，忠实还原 Python 的 heapq 解法。
// 用打包 (time<<20 | node) 的整数模拟 pair 比较。
int networkDelayTime(int** times, int timesSize, int* timesColSize, int N, int K) {
    // 构建邻接表：每个节点最多 timesSize 条出边
    int *head = (int*)malloc(sizeof(int) * (N + 1));
    int *to = (int*)malloc(sizeof(int) * timesSize);
    int *wt = (int*)malloc(sizeof(int) * timesSize);
    int *nxt = (int*)malloc(sizeof(int) * timesSize);
    for (int i = 0; i <= N; i++) head[i] = -1;
    for (int i = 0; i < timesSize; i++) {
        int u = times[i][0], v = times[i][1], w = times[i][2];
        to[i] = v; wt[i] = w; nxt[i] = head[u]; head[u] = i;
    }

    // 小顶堆，存打包后的 (time,node)
    long long *heap = (long long*)malloc(sizeof(long long) * (timesSize + 1));
    int hsz = 0;
    heap[hsz++] = ((long long)0 << 20) | K;

    int *dist = (int*)malloc(sizeof(int) * (N + 1));
    for (int i = 0; i <= N; i++) dist[i] = -1; // -1 表示未访问

    int visited = 0, ans = 0;
    while (hsz > 0) {
        // 弹出最小
        int top_idx = 0;
        for (int i = 1; i < hsz; i++) if (heap[i] < heap[top_idx]) top_idx = i;
        long long top = heap[top_idx];
        heap[top_idx] = heap[--hsz];
        int time = (int)(top >> 20), node = (int)(top & ((1 << 20) - 1));

        if (dist[node] == -1) {
            dist[node] = time;
            visited++;
            if (time > ans) ans = time;
            for (int e = head[node]; e != -1; e = nxt[e]) {
                heap[hsz++] = ((long long)(time + wt[e]) << 20) | to[e];
            }
        }
    }

    free(head); free(to); free(wt); free(nxt); free(heap); free(dist);
    return visited == N ? ans : -1;
}

// 882. Reachable Nodes In Subdivided Graph
#include "common.h"

// 邻接表：adj[i] 指向若干 (j, len, left) 记录，忠实移植 Python 的 defaultdict(dict)
typedef struct AdjNode {
    int j;
    int len;
    int left;
    struct AdjNode *next;
} AdjNode;

static AdjNode* adj[2005];
static int seen[2005];

static void adjAdd(int i, int j, int len) {
    AdjNode *nd = (AdjNode*)malloc(sizeof(AdjNode));
    nd->j = j; nd->len = len; nd->left = 0; nd->next = adj[i];
    adj[i] = nd;
}

static AdjNode* adjFind(int i, int j) {
    for (AdjNode *p = adj[i]; p; p = p->next)
        if (p->j == j) return p;
    return NULL;
}

int reachableNodes(int** edges, int edgesSize, int* edgesColSize, int M, int N) {
    (void)edgesColSize;
    for (int i = 0; i < N; i++) { adj[i] = NULL; seen[i] = 0; }
    // 构建邻接表
    for (int k = 0; k < edgesSize; k++) {
        int a = edges[k][0], b = edges[k][1], l = edges[k][2];
        adjAdd(a, b, l);
        adjAdd(b, a, l);
    }

    // 队列元素 (node, moves, pre)，容量取边数的两倍余量
    int cap = 2 * edgesSize + 16;
    int *qi = (int*)malloc(sizeof(int) * cap);
    int *qm = (int*)malloc(sizeof(int) * cap);
    int *qp = (int*)malloc(sizeof(int) * cap);
    int *ni = (int*)malloc(sizeof(int) * cap);
    int *nm = (int*)malloc(sizeof(int) * cap);
    int *np = (int*)malloc(sizeof(int) * cap);
    // (ni/nm/np 存放下一层)
    int qn = 0;
    qi[qn] = 0; qm[qn] = M; qp[qn] = -1; qn++; // 源点 0

    // BFS：逐层扩展，更新每条边可达步数上限
    while (qn > 0) {
        int nn = 0;
        for (int t = 0; t < qn; t++) {
            int i = qi[t], moves = qm[t], pre = qp[t];
            seen[i] = 1;
            for (AdjNode *e = adj[i]; e; e = e->next) {
                int j = e->j;
                if (moves > e->left) {
                    e->left = moves;
                    // 能穿过这条边且非前驱则继续扩展
                    if (moves > e->len && j != pre) {
                        ni[nn] = j; nm[nn] = moves - e->len - 1; np[nn] = i; nn++;
                    }
                }
            }
        }
        qn = 0;
        for (int t = 0; t < nn; t++) { qi[qn] = ni[t]; qm[qn] = nm[t]; qp[qn] = np[t]; qn++; }
    }

    // 每条边上可达的子节点数 = min(两端 left 之和, len)
    int ans = 0;
    for (int k = 0; k < edgesSize; k++) {
        int a = edges[k][0], b = edges[k][1], l = edges[k][2];
        int la = adjFind(a, b)->left;
        int lb = adjFind(b, a)->left;
        int s = la + lb;
        ans += (s < l) ? s : l;
    }
    int seenCnt = 0;
    for (int i = 0; i < N; i++) if (seen[i]) seenCnt++;
    free(qi); free(qm); free(qp); free(ni); free(nm); free(np);
    return ans + seenCnt;
}

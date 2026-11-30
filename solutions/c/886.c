// 886. Possible Bipartition
#include "common.h"

// 用前向星存“不喜欢”无向图；group 记录每个节点所属分组
static int head[2005];
static int to[40005];
static int nxt[40005];
static int ecnt;
static int group_arr[2005];

static void addEdge(int a, int b) {
    to[ecnt] = b; nxt[ecnt] = head[a]; head[a] = ecnt++;
}

// 尝试把 node 划分到组 p，冲突返回 false（忠实移植 Python 的递归 merge）
static bool mergeNode(int node, int p) {
    group_arr[node] = p;
    for (int e = head[node]; e != -1; e = nxt[e]) {
        int v = to[e];
        // v 已同组，或 v 未划分且其递归划分失败
        if (group_arr[v] == p ||
            (group_arr[v] == v && !mergeNode(v, -p))) {
            return false;
        }
    }
    return true;
}

bool possibleBipartition(int N, int** dislikes, int dislikesSize, int* dislikesColSize) {
    (void)dislikesColSize;
    for (int i = 0; i <= N; i++) { head[i] = -1; group_arr[i] = i; }
    ecnt = 0;
    // 建立不喜欢关系图（双向）
    for (int k = 0; k < dislikesSize; k++) {
        int a = dislikes[k][0], b = dislikes[k][1];
        addEdge(a, b);
        addEdge(b, a);
    }
    // 依次尝试给每个未划分节点分组
    for (int i = 1; i <= N; i++) {
        if (group_arr[i] == i && !mergeNode(i, 2001))
            return false;
    }
    return true;
}

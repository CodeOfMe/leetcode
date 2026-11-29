// 863. All Nodes Distance K in Binary Tree
#include "common.h"

// 用节点指针作下标构建无向邻接表，再 DFS 找距离 target 为 K 的节点。
// 节点数量有限（LeetCode 上 <= 500），这里用一个固定容量的边表近似 defaultdict(list)。
#define MAXN 1024
static struct TreeNode* nodes[MAXN]; // 指针到索引的简单映射
static int nodeCnt;
static int adjCnt[MAXN];
static int adj[MAXN][4]; // 每个节点最多 3 个邻居（父、左、右）

// 查找或登记节点对应的索引
static int indexOf(struct TreeNode* node) {
    for (int i = 0; i < nodeCnt; i++) if (nodes[i] == node) return i;
    nodes[nodeCnt] = node;
    return nodeCnt++;
}

// 建立邻接表：在父子之间双向连边
static void build(struct TreeNode* node) {
    if (!node) return;
    int u = indexOf(node);
    if (node->left) {
        int v = indexOf(node->left);
        adj[u][adjCnt[u]++] = v;
        adj[v][adjCnt[v]++] = u;
        build(node->left);
    }
    if (node->right) {
        int v = indexOf(node->right);
        adj[u][adjCnt[u]++] = v;
        adj[v][adjCnt[v]++] = u;
        build(node->right);
    }
}

static int* res;
static int resSize;
static int visited[MAXN];

// DFS 查找距离为 K 的节点，d 为当前深度
static void dfs2(int u, int d, int K) {
    if (d < K) {
        visited[u] = 1;
        for (int i = 0; i < adjCnt[u]; i++) {
            int v = adj[u][i];
            if (!visited[v]) dfs2(v, d + 1, K);
        }
        visited[u] = 0; // 回溯，标记为未访问
    } else {
        res[resSize++] = nodes[u]->val; // 深度等于 K，收集节点值
    }
}

int* distanceK(struct TreeNode* root, struct TreeNode* target, int K, int* returnSize) {
    nodeCnt = 0; resSize = 0;
    for (int i = 0; i < MAXN; i++) { adjCnt[i] = 0; visited[i] = 0; }
    build(root);
    int t = indexOf(target);
    res = (int*)malloc(sizeof(int) * MAXN);
    dfs2(t, 0, K);
    *returnSize = resSize;
    return res;
}

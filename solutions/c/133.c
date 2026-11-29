// 133. Clone Graph
#include "common.h"

// 本题节点带 neighbors 列表，common.h 未定义，自行给出最小定义
struct Node { int val; int neighborsSize; struct Node** neighbors; };

// 用开放寻址哈希表记录 val -> 新节点（val 在 1..100 内，直接数组即可）
static struct Node* visited[101];

// 深度优先搜索，递归地创建新节点及其邻居
static struct Node* dfs(struct Node* node) {
    if (node && node->val >= 1 && node->val <= 100 && !visited[node->val]) {
        // 创建新节点，记录其值
        struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
        newNode->val = node->val;
        newNode->neighborsSize = 0;
        newNode->neighbors = NULL;
        visited[node->val] = newNode;

        // 递归地为所有邻居创建新节点，并设置邻居列表
        int k = node->neighborsSize;
        newNode->neighbors = (struct Node**)malloc(sizeof(struct Node*) * (k > 0 ? k : 1));
        for (int i = 0; i < k; i++) {
            struct Node* nb = node->neighbors[i];
            struct Node* clone = visited[nb->val] ? visited[nb->val] : dfs(nb);
            newNode->neighbors[newNode->neighborsSize++] = clone;
        }
        return newNode;
    }
    return NULL;
}

struct Node* cloneGraph(struct Node* node) {
    for (int i = 0; i <= 100; i++) visited[i] = NULL;
    return dfs(node);
}

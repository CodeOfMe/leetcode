// 987. Vertical Order Traversal of a Binary Tree
#include "common.h"

typedef struct { int x, y, val; } Node;

static int cmpNode(const void* p, const void* q) {
    const Node* a = (const Node*)p;
    const Node* b = (const Node*)q;
    if (a->x != b->x) return a->x - b->x;
    if (a->y != b->y) return a->y - b->y;
    return a->val - b->val;
}

// DFS 收集 (x, y, val) 三元组
static void dfs(struct TreeNode* node, int x, int y, Node* arr, int* n) {
    if (!node) return;
    arr[(*n)++] = (Node){x, y, node->val};
    dfs(node->left, x - 1, y + 1, arr, n);
    dfs(node->right, x + 1, y + 1, arr, n);
}

int** verticalTraversal(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    Node* arr = (Node*)malloc(sizeof(Node) * 1024);
    int n = 0;
    dfs(root, 0, 0, arr, &n);
    qsort(arr, n, sizeof(Node), cmpNode);  // 按 x，再 y，再 val 排序

    int** res = (int**)malloc(sizeof(int*) * n);
    int* colsz = (int*)malloc(sizeof(int) * n);
    int cnt = 0, i = 0;
    // 按 x 分组
    while (i < n) {
        int j = i;
        while (j < n && arr[j].x == arr[i].x) j++;
        int len = j - i;
        int* g = (int*)malloc(sizeof(int) * len);
        for (int k = 0; k < len; k++) g[k] = arr[i + k].val;
        res[cnt] = g; colsz[cnt] = len; cnt++;
        i = j;
    }
    *returnSize = cnt;
    *returnColumnSizes = colsz;
    free(arr);
    return res;
}

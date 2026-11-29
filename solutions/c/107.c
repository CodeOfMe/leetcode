// 107. Binary Tree Level Order Traversal II
#include "common.h"

// 广度优先逐层收集每层节点值，最后逆序返回（从底到顶）。
int** levelOrderBottom(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    int** levels = NULL;
    int* colSizes = NULL;
    int cnt = 0;

    struct TreeNode** q = NULL;
    int qsize = 0;
    if (root) {
        q = (struct TreeNode**)malloc(sizeof(struct TreeNode*));
        q[qsize++] = root;
    }
    while (qsize > 0) {
        // 收集当前层节点值
        int* vals = (int*)malloc(sizeof(int) * qsize);
        for (int i = 0; i < qsize; i++) vals[i] = q[i]->val;
        levels = (int**)realloc(levels, sizeof(int*) * (cnt + 1));
        colSizes = (int*)realloc(colSizes, sizeof(int) * (cnt + 1));
        levels[cnt] = vals;
        colSizes[cnt] = qsize;
        cnt++;
        // 下一层（先左后右）
        struct TreeNode** nq = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * (2 * qsize));
        int nsize = 0;
        for (int i = 0; i < qsize; i++) {
            if (q[i]->left) nq[nsize++] = q[i]->left;
            if (q[i]->right) nq[nsize++] = q[i]->right;
        }
        free(q);
        q = nq;
        qsize = nsize;
    }
    // 逆序 levels 与 colSizes
    for (int a = 0, b = cnt - 1; a < b; a++, b--) {
        int* tv = levels[a]; levels[a] = levels[b]; levels[b] = tv;
        int tc = colSizes[a]; colSizes[a] = colSizes[b]; colSizes[b] = tc;
    }
    *returnSize = cnt;
    *returnColumnSizes = colSizes;
    return levels;
}

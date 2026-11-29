// 102. Binary Tree Level Order Traversal
#include "common.h"

// 广度优先逐层遍历：q 为当前层节点数组，每层收集值后展开成下一层。
int** levelOrder(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    // 结果集合
    int** res = NULL;
    int* colSizes = NULL;
    int cnt = 0;

    // 当前层节点数组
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
        res = (int**)realloc(res, sizeof(int*) * (cnt + 1));
        colSizes = (int*)realloc(colSizes, sizeof(int) * (cnt + 1));
        res[cnt] = vals;
        colSizes[cnt] = qsize;
        cnt++;
        // 展开下一层（先左后右，跳过空）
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
    *returnSize = cnt;
    *returnColumnSizes = colSizes;
    return res;
}

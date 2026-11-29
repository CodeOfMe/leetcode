// 103. Binary Tree Zigzag Level Order Traversal
#include "common.h"

// 逐层遍历，偶数层正序、奇数层倒序加入结果。
int** zigzagLevelOrder(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    int** res = NULL;
    int* colSizes = NULL;
    int cnt = 0;

    struct TreeNode** q = NULL;
    int qsize = 0;
    if (root) {
        q = (struct TreeNode**)malloc(sizeof(struct TreeNode*));
        q[qsize++] = root;
    }
    int i = 0;   // 层号
    while (qsize > 0) {
        // add 为当前层（奇数层倒序），收集节点值
        int* vals = (int*)malloc(sizeof(int) * qsize);
        if (i % 2 == 0) {
            for (int k = 0; k < qsize; k++) vals[k] = q[k]->val;
        } else {
            for (int k = 0; k < qsize; k++) vals[k] = q[qsize - 1 - k]->val;
        }
        res = (int**)realloc(res, sizeof(int*) * (cnt + 1));
        colSizes = (int*)realloc(colSizes, sizeof(int) * (cnt + 1));
        res[cnt] = vals;
        colSizes[cnt] = qsize;
        cnt++;
        // 下一层（先左后右）
        struct TreeNode** nq = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * (2 * qsize));
        int nsize = 0;
        for (int k = 0; k < qsize; k++) {
            if (q[k]->left) nq[nsize++] = q[k]->left;
            if (q[k]->right) nq[nsize++] = q[k]->right;
        }
        free(q);
        q = nq;
        qsize = nsize;
        i++;
    }
    *returnSize = cnt;
    *returnColumnSizes = colSizes;
    return res;
}

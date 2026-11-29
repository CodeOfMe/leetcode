// 515. Find Largest Value in Each Tree Row
#include "common.h"

// 给定二叉树根节点，返回每一层中的最大值。逐层 BFS，每层取节点值的最大值。
int* largestValues(struct TreeNode* root, int* returnSize) {
    int* res = NULL;
    int cnt = 0;

    struct TreeNode** q = NULL;
    int qsize = 0;
    if (root) {
        q = (struct TreeNode**)malloc(sizeof(struct TreeNode*));
        q[qsize++] = root;
    }
    while (qsize > 0) {
        // 当前层的最大值
        int mx = q[0]->val;
        for (int i = 1; i < qsize; i++)
            if (q[i]->val > mx) mx = q[i]->val;
        res = (int*)realloc(res, sizeof(int) * (cnt + 1));
        res[cnt++] = mx;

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
    free(q);
    *returnSize = cnt;
    return res;
}

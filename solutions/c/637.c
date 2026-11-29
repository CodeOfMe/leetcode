// 637. Average of Levels in Binary Tree
#include "common.h"

// 广度优先逐层遍历，记录每层节点值之和除以节点个数得到平均值
double* averageOfLevels(struct TreeNode* root, int* returnSize) {
    double* avg = NULL;
    int cnt = 0;

    // 当前层节点数组
    struct TreeNode** q = NULL;
    int qsize = 0;
    if (root) {
        q = (struct TreeNode**)malloc(sizeof(struct TreeNode*));
        q[qsize++] = root;
    }
    while (qsize > 0) {
        // 计算当前层平均值
        long long sm = 0;
        for (int i = 0; i < qsize; i++) sm += q[i]->val;
        avg = (double*)realloc(avg, sizeof(double) * (cnt + 1));
        avg[cnt++] = (double)sm / qsize;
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
    return avg;
}

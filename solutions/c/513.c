// 513. Find Bottom Left Tree Value
#include "common.h"

// 逐层 BFS：每层第一个节点的值即该层最左值，最后一层的最左值即答案。
int findBottomLeftValue(struct TreeNode* root) {
    struct TreeNode** q = (struct TreeNode**)malloc(sizeof(struct TreeNode*));
    int qsize = 0;
    q[qsize++] = root;
    int left = root->val;

    while (qsize > 0) {
        left = q[0]->val;   // 当前层最左节点的值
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
    return left;
}

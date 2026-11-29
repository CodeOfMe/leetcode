// 623. Add One Row to Tree
#include "common.h"

struct TreeNode* addOneRow(struct TreeNode* root, int v, int d) {
    // 初始化队列和深度计数器
    struct TreeNode** q = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * 4096);
    int qsize = 0;
    q[qsize++] = root;
    int depth = 1;

    // 遍历至目标插入行的父节点所在的层级
    while (depth != d) {
        struct TreeNode** nq = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * (2 * qsize));
        int nsize = 0;
        for (int i = 0; i < qsize; i++) {
            if (q[i]->left) nq[nsize++] = q[i]->left;
            if (q[i]->right) nq[nsize++] = q[i]->right;
        }
        free(q);
        q = nq;
        qsize = nsize;
        depth++;
    }

    // 当插入行不在根节点时，创建新节点并连接到原树
    if (d != 1) {
        for (int i = 0; i < qsize; i++) {
            struct TreeNode* node = q[i];
            struct TreeNode* oldLeft = node->left;
            struct TreeNode* oldRight = node->right;
            node->left = (struct TreeNode*)malloc(sizeof(struct TreeNode));
            node->left->val = v; node->left->left = oldLeft; node->left->right = NULL;
            node->right = (struct TreeNode*)malloc(sizeof(struct TreeNode));
            node->right->val = v; node->right->left = NULL; node->right->right = oldRight;
        }
        free(q);
        return root;
    }
    // 当插入行为根节点所在的行时，创建新根节点并连接原树
    else {
        free(q);
        struct TreeNode* first = (struct TreeNode*)malloc(sizeof(struct TreeNode));
        first->val = v; first->left = root; first->right = NULL;
        return first;
    }
}

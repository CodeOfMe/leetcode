// 958. Check Completeness of a Binary Tree
#include "common.h"

// 层序遍历，遇到空节点后若再出现非空节点则不是完全二叉树
bool isCompleteTree(struct TreeNode* root) {
    int cap = 512, head = 0, tail = 0;
    struct TreeNode** q = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * cap);
    q[tail++] = root;
    bool seenNull = false;
    while (head < tail) {
        struct TreeNode* node = q[head++];
        if (!node) { seenNull = true; continue; }
        if (seenNull) { free(q); return false; } // 空节点之后仍有非空节点
        if (tail + 2 > cap) { cap *= 2; q = (struct TreeNode**)realloc(q, sizeof(struct TreeNode*) * cap); }
        q[tail++] = node->left;
        q[tail++] = node->right;
    }
    free(q);
    return true;
}

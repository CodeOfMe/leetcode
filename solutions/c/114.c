// 114. Flatten Binary Tree to Linked List
#include "common.h"

// 后序递归：把左子树整体移到右链上，返回调整后该子树的最右节点
static struct TreeNode* traverse(struct TreeNode* node) {
    if (!node) return NULL;
    struct TreeNode* left = traverse(node->left);
    struct TreeNode* right = traverse(node->right);
    if (node->left) {
        // 左子树移到右子树位置，断开左链接
        node->right = node->left;
        node->left = NULL;
    }
    // 返回调整后的最右侧节点
    if (right) return right;
    if (left) return left;
    return node;
}

// 原地展开为右链
void flatten(struct TreeNode* root) {
    traverse(root);
}

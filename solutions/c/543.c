// 543. Diameter of Binary Tree
#include "common.h"

// 忠实移植 Python：DFS 返回以该节点向下的最长路径长度，同时用全局 res 记录左右路径之和的最大值。
static int g_res;

static int traverse(struct TreeNode* node) {
    if (!node) return 0;
    int left = traverse(node->left);
    int right = traverse(node->right);
    if (left + right > g_res) g_res = left + right;
    return 1 + (left > right ? left : right);
}

int diameterOfBinaryTree(struct TreeNode* root) {
    g_res = 0;
    traverse(root);
    return g_res;
}

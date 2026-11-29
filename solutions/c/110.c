// 110. Balanced Binary Tree
#include "common.h"

// 计算节点高度，返回 -1 表示子树不平衡，否则返回高度
static int computeHeight(struct TreeNode* node) {
    if (!node) return 0;                       // 空节点高度为 0
    int left_h = computeHeight(node->left);
    int right_h = computeHeight(node->right);
    // 任一子树不平衡或左右高度差大于 1，则返回 -1
    if (left_h == -1 || right_h == -1) return -1;
    int diff = left_h - right_h;
    if (diff < 0) diff = -diff;
    if (diff > 1) return -1;
    return (left_h > right_h ? left_h : right_h) + 1;
}

// 判断二叉树是否平衡：高度结果不为 -1 即平衡
bool isBalanced(struct TreeNode* root) {
    return computeHeight(root) != -1;
}

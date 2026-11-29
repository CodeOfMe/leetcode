// 104. Maximum Depth of Binary Tree
#include "common.h"

// 递归计算左右子树深度，取较大值加一；空节点返回当前深度。
static int depth(struct TreeNode* root, int d) {
    if (!root) return d;
    int l = depth(root->left, d + 1);
    int r = depth(root->right, d + 1);
    return l > r ? l : r;
}

int maxDepth(struct TreeNode* root) {
    return depth(root, 0);
}

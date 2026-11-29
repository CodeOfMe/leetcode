// 814. Binary Tree Pruning
#include "common.h"

// 后序剪枝：先递归剪左右子树，若当前节点值为 0 且剪完后成了叶子，则删除它
struct TreeNode* pruneTree(struct TreeNode* root) {
    if (!root) return NULL;
    root->left = pruneTree(root->left);
    root->right = pruneTree(root->right);
    if (!root->left && !root->right && root->val == 0) {
        return NULL;
    }
    return root;
}

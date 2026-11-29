// 700. Search in a Binary Search Tree
#include "common.h"

// 二叉搜索树查找：目标小于当前节点往左，大于往右，否则返回当前节点
struct TreeNode* searchBST(struct TreeNode* root, int val) {
    if (root && val < root->val)
        return searchBST(root->left, val);
    else if (root && val > root->val)
        return searchBST(root->right, val);
    return root;
}

// 951. Flip Equivalent Binary Trees
#include "common.h"

bool flipEquiv(struct TreeNode* root1, struct TreeNode* root2) {
    if (!root1 || !root2) return root1 == root2; // 同时为空才等价
    // 左子节点不匹配（值不同或一方缺失）时，翻转 root1 的左右子树
    if ((root1->left && root2->left && root1->left->val != root2->left->val)
        || (!root1->left && root2->left)
        || (root1->left && !root2->left)) {
        struct TreeNode* tmp = root1->left;
        root1->left = root1->right;
        root1->right = tmp;
    }
    return root1->val == root2->val
        && flipEquiv(root1->left, root2->left)
        && flipEquiv(root1->right, root2->right);
}

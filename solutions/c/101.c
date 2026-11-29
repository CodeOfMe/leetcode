// 101. Symmetric Tree
#include "common.h"

// 检查两棵子树是否互为镜像：都空则对称；一空则否；
// 否则比较值，并递归 (左左,右右) 与 (左右,右左)。
static bool isMirror(struct TreeNode* left, struct TreeNode* right) {
    if (!left && !right) return true;
    if (!left || !right) return false;
    if (left->val == right->val) {
        return isMirror(left->left, right->right) &&
               isMirror(left->right, right->left);
    }
    return false;
}

bool isSymmetric(struct TreeNode* root) {
    if (!root) return true;   // 空树是对称的
    return isMirror(root->left, root->right);
}
